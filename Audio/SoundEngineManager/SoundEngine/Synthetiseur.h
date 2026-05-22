//Synthetiseur.h
#pragma once

//Mini Audio est le moteur de son (Ne pas ouvrir la classe car c'est une classe All-in-One donc assez lourde pour certains PC)
#include "miniaudio.h"
//Mutex permet de gérer la coordination entre plusieurs threads, ici on utilisera 2 threads (1 pour le moteur audio et 1 pour l'affichage/les fonctions diverses).
#include <mutex>

#include <vector>
#include <string>
#include <QString>
#include <QStringList>


//Nombre maximum de voix (default = 6 notes/acords * 6 acords)
#define MAX_VOIX 36
//Nombre maximum d'harmoniques
#define MAX_HARMONIQUES 8

//Listes des presets disponibles, utile pour les instruments
enum WaveType
{
    WAVE_SINE, //Sinus par défaut de Mini audio
    WAVE_SQUARE, //Onde carrée de Mini audio
    WAVE_SAWTOOTH, //Onde en dents de scie de Mini audio
    WAVE_ORGAN,    //Orgue
    WAVE_EPIANO,   //Piano électronique
    WAVE_GRAND_PIANO, //Grand Piano type Yamaha
    WAVE_MELANCOLIC_PIANO, //Piano plus doux et moins chaleureux, Another Love :)
    WAVE_CUSTOM //Onde custom pour les instruments custom (utilisation de sommes d'ondes)
};

//Différents états des touches qui sont interprétés par le moteur.
enum EtatEnv { IDLE, ATTACK, SUSTAIN, RELEASE };

//Structure instrument (plus facile à manipuler que des données déjà inscrite dans le moteur audio)
struct Instrument
{
    //Identifiant de l'instrument
    QString I_iD;
    //Nom de l'instrument
    QString I_nom;
    //Type d'onde qui permettra de déterminer comment le calcul se fera dans le moteur
    WaveType I_waveform;

    //Tableau des harmoniques, si un des types par défaut de Mini audio est sélectionné il sera à 0.0f
    float I_harmonicVolumes[8] = {0.0f};

    //Variables de l'envellope
    float I_attackTimeMs = 10.0f;
    float I_releaseTimeMs = 200.0f;
    bool I_sustainInfinite = true;
    float I_sustainTimeMs = 0.0f;
    bool I_enableDetuning = false;
    //Format virtuel, en réel le son est toujours 32 bits mais on peut lui donner un aspect 8 ou 16 bits avec de l'écrassement de bits.
    int I_formatBits = 32;

    //Les instruments par défaut ne sont pas supprimables
    bool I_isDefault = false;

    // Fonction utilitaire statique pour générer facilement les instruments préconfigurés selon sa forme d'onde.
    static Instrument creerPresetDefaut(WaveType type);
};

//Cette structure s'occupe de la gestion de l'envellope, de l'état de la note et plus particulièrement de son volume
struct EnveloppeAHR
{
    //État actuel de l'enveloppe
    EtatEnv E_State = IDLE;

    //Coefficient de E_volume actuel (compris entre 0.0f et 1.0f)
    float E_volume = 0.0f;

    //Valeur à ajouter au volume à chaque échantillon pendant la phase d'Attack
    float E_increment_attack;

    //Valeur à soustraire au volume à chaque échantillon pendant la phase de Release
    float E_decrement_release;

    //--- Gestion de Sustain ---

    //Nombre total d'échantillons autorisés pour la phase de Sustain (si non infini)
    float E_sustain_max_samples;

    //Compteur actuel d'échantillons depuis le début de la phase de Sustain
    float E_current_sustain_samples;

    //Si vrai, le son reste au niveau maximum tant que la touche est enfoncée
    bool E_is_sustain_infinite;

    /*
    Configure les paramètres temporels de l'enveloppe.
    sampleRate La fréquence d'échantillonnage du moteur audio (ex: 44100 ou 48000 Hz).
    attackMs La durée de la phase d'attaque en millisecondes.
    releaseMs La durée de la phase de relâchement en millisecondes.
    sustainMs La durée maximale du maintien (0.0f = maintien infini tant que déclenché).
    */
    void configurate(float sampleRate, float attackMs, float releaseMs, float sustainMs = 0.0f)
    {
        E_increment_attack = 1.0f / (sampleRate * (attackMs / 1000.0f));
        E_decrement_release = 1.0f / (sampleRate * (releaseMs / 1000.0f));

        if (sustainMs > 0.0f)
        {
            E_sustain_max_samples = sampleRate * (sustainMs / 1000.0f);
            E_is_sustain_infinite = false;
        }
        else
        {
            E_is_sustain_infinite = true;
        }
    }

    /*
     * Calcule et renvoie le multiplicateur de E_volume pour l'échantillon actuel.
     * touch_triggered Indique si le laser est actuellement coupé
     * sustain_actif Indique si le sustain est activé ou non
     * Le coefficient de E_volume flottant (entre 0.0f et 1.0f).
     */
    float calculerNiveau(bool touch_triggered, bool sustain_actif)
    {
        // Le doigt est considéré comme relâché seulement si le laser n'est pas coupé et que le sustain globale est nul
        //Ce comportement n'est utilisé que pour le moteur audio (Envellope only)
        //le moteur visuel (ainsi que tout le logiciel) lui sait que la touche n'est plus pressé.
        bool finger_release = !touch_triggered && !sustain_actif;

        //Si on relâche la note, on passe directement en phase de Release
        if (finger_release && E_State != IDLE && E_State != RELEASE)
        {
            E_State = RELEASE;
        }

        // --- Gestion des états de l'envellope ---

        if (E_State == ATTACK)
        {
            E_volume += E_increment_attack;
            if (E_volume >= 1.0f)
            {
                E_volume = 1.0f;
                E_State = SUSTAIN;
                E_current_sustain_samples = 0; // On démarre le chronomètre
            }
        }
        else if (E_State == SUSTAIN)
        {
            //Le chronomètre tourne si le sustain n'est pas infini
            if (!E_is_sustain_infinite)
            {
                E_current_sustain_samples++; // À chaque frame, on ajoute 1

                // Si le temps est écoulé, on force le passage en RELEASE
                if (E_current_sustain_samples >= E_sustain_max_samples)
                {
                    E_State = RELEASE;
                }
            }
        }
        else if (E_State == RELEASE)
        {
            E_volume -= E_decrement_release;

            if (E_volume <= 0.0f)
            {
                E_volume = 0.0f;
                E_State = IDLE; // L'enveloppe a fini son cycle
            }
        }

        return E_volume;
    }
};

//Une Voix = une note, chaque voix gère sa propre fréquence, ses harmoniques et son cycle d'enveloppe.
struct Voix {

    //Générateur mathématique
    ma_waveform V_oscillator[MAX_HARMONIQUES];

    //Envellope
    EnveloppeAHR V_enveloppe;

    //Fréquence de la note
    float V_frequency = 0.0f;

    //Stoque l'état de la touche
    bool V_KeyPressed = false;
};

//Classe principale du projet permettant de gérer le moteur audio de MiniAudio
//ainsi que de gérer les autres fonctions qui viennent en "surcouche" du moteur audio principal
class SoundEngine
{
public:
    //Constructeur et destructeur
    SoundEngine();
    ~SoundEngine();

    //Démarrer le moteur de son
    void start();
    //Arrêter le moteur de son
    void stop();

    //Fonctions de lecture pour les notes
    void playNote(float frequence);
    void stopNote(float frequence);

    //--SETTERS--//
    //Fonction permettant de continuer la note à l'infini
    void setSustain(bool actif);

    //Fonction permettant de fixer le gain du moteur audio (utilisé pour le volume pour éviter de gérer le son avec windows).
    void setGlobalGain(float gain);

    //Fonction permettant de fixer le volume d'une harmoniques spécifique de l'sintrument séletionné
    void setHarmonicVolume(int index, float volume);

    //Fonction permettant au panneu de gauche de pouvoir changer l'octave actuel sans modifier les notes.
    void setOctaveShift(int shift) { m_octaveShift = shift; }

    //Fonction permettant de fixer quelle quantitée du sample audio sera réverbéré, la deuxième fonction permet elle de gérer le temps de cette réverbération.
    void setReverbAmount(int percent) { m_reverbAmount = percent / 100.0f; }
    void setReverbTime(int milliseconds);

    // Fonction interne qui remplie une zone mémoire alloué par le callback du moteur audio interne
    void processAudio(float* output, ma_uint32 frameCount);

    //Fonction permettant de récupérer la liste des devices en sortie sonore
    std::vector<std::string> listerCartesSons();

    //Fonction récupérant un istrument pour initialiser
    void appliquerInstrument(const Instrument& config);

    //--GETTERS--//
    const Instrument& getInstrumentActuel() const { return m_instrumentActuel; }
    //Permet de lister les cartes son et de sélectionner celle qu'on veut
    QStringList getAvailableAudioDevices();

    //Permet de relancer le moteur audio sur la carte son sélectionnée.
    void restartAudioDevice(int deviceIndex, int sampleRate);

private:

    //Périphérique de sortie
    ma_device m_device;

    //Tableau où sont stockés les m_voices
    Voix m_voices[MAX_VOIX];

    //Etat actuel du sustain
    bool m_sustain_state = false;

    //mutex -> Agis comme un cadenas qui peut s'ouvrir et se fermer, utile pour ne pas casser des données modifiés par un thread pendant que l'autre tourne.
    std::mutex locker;

    //gain du moteur audio (1 = volume max, on l'utilise pour le volume)
    float m_globalGain = 1.0f;

    //Volumes des harmoniques (par défaut : 1 en 0 puis divisions par 2).
    float m_harmonicVolumes[MAX_HARMONIQUES] = {1.0f, 0.5f, 0.25f, 0.125f, 0.0625f, 0.03125f, 0.0f, 0.0f};

    // Le moteur garde une copie de la configuration de l'instrument
    Instrument m_instrumentActuel;


    //Variable qui stocke le shift de l'octave qui par défaut est 0
    int m_octaveShift = 0; // Entre -3 et 3

    // --- REVERB & DELAY ---
    float m_reverbAmount = 0.0f;
    //Taille maximale en octet du buffer pour chaque côté (240 0000 octet = 234.375Ko), total = 468.75 Ko
    static const int MAX_REVERB_BUFFER_SIZE = 240000;
    float m_reverbBufferLeft[MAX_REVERB_BUFFER_SIZE] = {0};
    float m_reverbBufferRight[MAX_REVERB_BUFFER_SIZE] = {0};

    //Variables qui permet de gérer la position de la réverbération individuellement du moteur audio (permet de faireu un buffer circulaire)
    int m_reverbIndex = 0;

    // La taille utilisée actuellement (Par défaut : 24000 valeurs = 0.5s)
    int m_currentReverbSize = 24000;

    //Permet de lister les cartes son et de sélectionner celle qu'on veut
    ma_context m_context;
    ma_device_info* m_playbackDeviceInfos;
    ma_uint32 m_playbackDeviceCount;
};
