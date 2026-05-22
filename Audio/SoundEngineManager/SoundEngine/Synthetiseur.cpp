// Synthetiseur.cpp
#define MINIAUDIO_IMPLEMENTATION
#include "Synthetiseur.h"
#include <iostream>

// Le callback "global" qui fait le pont vers notre classe, cette fonction n'existe pas dans la classe est n'est connue que par la device
//Cette fonction connait automatiquement pDevice car elle est appelé à partir d'elle
//Output est une adresse dans la ram pour le moment elle pointe vers rien, framecount connait le nombre de frame que l'on peut stocker dans output
//FrameCount = TailleDispo / (Number of channel * taille du symbol/frame)
void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount)
{
    //On informe le compilateur que l'on ne va pas utiliser cette variable.
    Q_UNUSED(pInput);

    //Ici on va caster le (void)pDevice->pUserData en type SoundEngine car on sait qu'il fait cette taille car on lui a passé l'instance de la classe dans sa config
    //Du coup on initialise un pointeur sur l'adresse du moteur que l'on a instancié pour pouvoir avoir accès à sa fonction de process audio
    SoundEngine* engine = (SoundEngine*)pDevice->pUserData;

    //Fonction de calcul des voix(tableau de float car format = float, nombre de frames à générer)
    engine->processAudio((float*)pOutput, frameCount);

    if (engine->getInstrumentActuel().I_formatBits < 32) {

        // On récupère le buffer final (un tableau de floats entre -1.0 et 1.0)
        float* pOutFloat = (float*)pOutput;
        int numSamples = frameCount * pDevice->playback.channels; // Nb total d'échantillons

        // On calcule le nombre de "marches d'escalier" possibles.
        // Ex pour 8 bits : 2^8 = 256 valeurs possibles
        float steps = std::pow(2.0f, engine->getInstrumentActuel().I_formatBits);

        for (int i = 0; i < numSamples; ++i) {
            //Quantification (si 8 bits ou 16 bits)
            pOutFloat[i] = std::round(pOutFloat[i] * steps) / steps;
        }
    }
}

SoundEngine::SoundEngine()
{
    // Initialisation des paramètres par défaut
    for (int h = 0; h < 8; ++h) {
        m_harmonicVolumes[h] = 0.0f;
    }

    // Configuration mathématique des oscillateurs
    // Modèle de base : 32 bits flottant, Stéréo, 48 kHz, Sinusoïde, Amplitude 1.0, Fréquence 0 Hz
    ma_waveform_config configBase = ma_waveform_config_init(
        ma_format_f32, 2, 48000, ma_waveform_type_sine, 1.0, 0.0
        );

    // Allocation et initialisation des oscillateurs pour chaque harmonique de chaque voix
    for (int i = 0; i < MAX_VOIX; ++i) {
        for (int h = 0; h < MAX_HARMONIQUES; ++h) {
            ma_waveform_init(&configBase, &m_voices[i].V_oscillator[h]);
        }
    }

    //Initialisation de miniaudio
    // Création du contexte global pour interagir avec le système
    if (ma_context_init(nullptr, 0, nullptr, &m_context) != MA_SUCCESS) {
        std::cerr << "Erreur : Échec de l'initialisation du contexte miniaudio." << std::endl;
    }

    // Énumération des périphériques audio connectés à l'ordinateur
    ma_context_get_devices(&m_context, &m_playbackDeviceInfos, &m_playbackDeviceCount, nullptr, nullptr);

    //Configuration du périphérique de lecture
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format   = ma_format_f32;
    deviceConfig.playback.channels = 2;
    deviceConfig.sampleRate        = 48000;

    //Liaison du callback et transmission de l'instance courante
    deviceConfig.dataCallback      = data_callback;
    deviceConfig.pUserData         = this;

    // Demande d'accès exclusif ou partagé à la carte son matérielle
    if (ma_device_init(&m_context, &deviceConfig, &m_device) != MA_SUCCESS) {
        std::cerr << "Erreur : Échec de l'initialisation de la carte son." << std::endl;
    }
}

//Fermeture
SoundEngine::~SoundEngine()
{
    ma_device_uninit(&m_device);
    ma_context_uninit(&m_context);
}

void SoundEngine::start()
{
    ma_device_start(&m_device);
}

void SoundEngine::stop()
{
    ma_device_stop(&m_device);
}

//Prend un format float pour avoir un son de bonne qualité
void SoundEngine::processAudio(float* output, ma_uint32 frameCount)
{
    //Evite le race condition (permet de locker la valeur dans le thread pendant la modification)
    //Le gardien des lock prend en arguments un locker qu'il va fermer pendant l'exécution de la fonction, il le ré-ouvrira à l'accolade de fin
    std::lock_guard<std::mutex> lock(locker);

    //On va calculer chaque frame pour chaque voix
    for (ma_uint32 i = 0; i < frameCount; ++i)
    {
        //Son stéréo donc on calcule pour la gauche et la droite
        float LeftSum = 0;
        float RightSum = 0;

        for (int v = 0; v < MAX_VOIX; ++v)
        {
            if (m_voices[v].V_enveloppe.E_State != IDLE)
            {
                float frame_mix_left = 0.0f;
                float frame_mix_right = 0.0f;

                // On boucle sur les 8 harmoniques
                for (int h = 0; h < MAX_HARMONIQUES; ++h) {
                    //Si le volume de l'harmonique est quasi nulle on la calcule pas
                    if (m_harmonicVolumes[h] > 0.02f) {
                        float frame_temp[2];
                        ma_waveform_read_pcm_frames(&m_voices[v].V_oscillator[h], frame_temp, 1, NULL);

                        // On additionne au mix en appliquant le volume spécifique de cette harmonique
                        frame_mix_left += frame_temp[0] * m_harmonicVolumes[h];
                        frame_mix_right  += frame_temp[1] * m_harmonicVolumes[h];
                    }
                }

                // On applique l'enveloppe ADSR sur le mix total de la note
                float volume_enveloppe = m_voices[v].V_enveloppe.calculerNiveau(m_voices[v].V_KeyPressed, m_sustain_state);

                LeftSum += frame_mix_left * volume_enveloppe;
                RightSum += frame_mix_right * volume_enveloppe;
            }
        //Calcul des échantillons de sortie, 0.15 permet d'éviter du clipping (penser à implémenter tanh)
        //Update 18/05/2026: tanh n'est toujours pas implémenté même après la fin du projet mais c'est noté si continuité du projet il doit y avoir un jour.
        output[i*2]     = LeftSum * 0.15f * m_globalGain;
        output[i*2 + 1] = RightSum * 0.15f * m_globalGain;

        // APPLICATION DE LA REVERB

        //Lire la reverb du passé
        float pastL = m_reverbBufferLeft[m_reverbIndex];
        float pastR = m_reverbBufferRight[m_reverbIndex];

        //Créer le mélange (Son Actuel + Écho de la reverb)
        float mixL = LeftSum + (pastL * m_reverbAmount);
        float mixR = RightSum + (pastR * m_reverbAmount);

        //Sauvegarder ce mélange pour la reverbération future
        m_reverbBufferLeft[m_reverbIndex] = mixL;
        m_reverbBufferRight[m_reverbIndex] = mixR;

        //Avancer dans le temps (Buffer circulaire vue en IMN)
        m_reverbIndex++;

        if (m_reverbIndex >= m_currentReverbSize) {
            m_reverbIndex = 0;
        }

        // Sortie finale vers MiniAudio
        output[i*2]     = mixL * 0.15f * m_globalGain;
        output[i*2 + 1] = mixR * 0.15f * m_globalGain;
    }
}
}

void SoundEngine::playNote(float frequence)
{
    // Evite le race condition (permet de locker la valeur dans le thread pendant la modification)
    std::lock_guard<std::mutex> lock(locker);

    // --- CALCUL DE LA FRÉQUENCE DÉCALÉE---
    // std::pow(2.0f, m_octaveShift) fait le calcul (*2^octave)
    float freqDecalee = frequence * std::pow(2.0f, m_octaveShift);

    //Vérifier si la touche est déjà enfoncée
    for (int i = 0; i < MAX_VOIX; ++i)
    {
        // On vérifie avec la fréquence originale envoyée par l'interface
        if (m_voices[i].V_frequency == frequence && m_voices[i].V_KeyPressed)
        {
            return;
        }
    }

    //Trouver une voix libre
    for (int i = 0; i < MAX_VOIX; ++i) {
        if (m_voices[i].V_enveloppe.E_State == IDLE) {

            //On garde la fréquence originale en mémoire pour que stopNote puisse la retrouver.
            m_voices[i].V_frequency = frequence;
            m_voices[i].V_KeyPressed = true;
            m_voices[i].V_enveloppe.E_State = ATTACK;

            // Déterminer le type d'onde pour la note de base
            ma_waveform_type baseType = ma_waveform_type_sine;
            if (m_instrumentActuel.I_waveform == WAVE_SQUARE) baseType = ma_waveform_type_square;
            else if (m_instrumentActuel.I_waveform == WAVE_SAWTOOTH) baseType = ma_waveform_type_sawtooth;

            // On règle la fréquence des 8 oscillateurs
            for (int h = 0; h < MAX_HARMONIQUES; ++h) {

                // La fondamentale (h=0) prend la forme parfaite demandée.
                // Les autres (h>0) restent des sinus pour la synthèse additive (Custom seulement).
                ma_waveform_set_type(&m_voices[i].V_oscillator[h], (h == 0) ? baseType : ma_waveform_type_sine);

                float n = h + 1; // Numéro de l'harmonique (1, 2, 3...)

                float freqHarmonique = freqDecalee * n;

                if (m_instrumentActuel.I_waveform == WAVE_GRAND_PIANO || m_instrumentActuel.I_waveform == WAVE_MELANCOLIC_PIANO) {
                    float inharmonicite = 0.0004f;
                    // On calcule la raideur à partir de freqDecalee
                    freqHarmonique = freqDecalee * n * std::sqrt(1.0f + inharmonicite * (n * n));
                }

                //DETUNING
                if (m_instrumentActuel.I_enableDetuning) {
                    // Le décalage crée un effet de "plusieurs cordes frappées en même temps"
                    float decalage = h * freqHarmonique * 0.002f;
                    freqHarmonique += decalage;
                }

                ma_waveform_set_frequency(&m_voices[i].V_oscillator[h], freqHarmonique);
            }
            break;
        }
    }
}

void SoundEngine::stopNote(float frequence)
{
    std::lock_guard<std::mutex> lock(locker);

    for (int i = 0; i < MAX_VOIX; ++i) {
        if (m_voices[i].V_frequency == frequence && m_voices[i].V_KeyPressed) {
            m_voices[i].V_KeyPressed = false;
        }
    }
}

void SoundEngine::setGlobalGain(float gain) {
    // On verrouille le thread le temps de changer la valeur
    std::lock_guard<std::mutex> lock(locker);

    //On évite que les valeurs dépassent 1 ou aillent en dessous de 0
    if (gain < 0.0f) {
        m_globalGain = 0.0f;
    } else if (gain > 1.0f) {
        m_globalGain = 1.0f;
    } else {
        m_globalGain = gain;
    }
}

void SoundEngine::setHarmonicVolume(int index, float volume) {
    if (index >= 0 && index < MAX_HARMONIQUES) {
        std::lock_guard<std::mutex> lock(locker);
        m_harmonicVolumes[index] = volume;
    }
}

void SoundEngine::appliquerInstrument(const Instrument& config) {
    std::lock_guard<std::mutex> lock(locker);

    // On sauvegarde la config
    m_instrumentActuel = config;

    //On copie les volumes harmoniques
    for (int h = 0; h < 8; ++h) {
        m_harmonicVolumes[h] = config.I_harmonicVolumes[h];
    }

    //On configure l'enveloppe pour toutes les voix
    float sustainParam = config.I_sustainInfinite ? 0.0f : config.I_sustainTimeMs;
    for (int i = 0; i < MAX_VOIX; ++i) {
        m_voices[i].V_enveloppe.configurate(48000.0f, config.I_attackTimeMs, config.I_releaseTimeMs, sustainParam);
    }
}

QStringList SoundEngine::getAvailableAudioDevices() {
    QStringList list;
    list.append("Périphérique par défaut (OS)");

    // On force Miniaudio à scanner les périphériques à l'instant T,
    // ce qui mettra à jour m_playbackDeviceInfos et m_playbackDeviceCount
    ma_context_get_devices(&m_context, &m_playbackDeviceInfos, &m_playbackDeviceCount, NULL, NULL);

    // On ajoute tous les périphériques trouvés lors de ce nouveau scan
    for (ma_uint32 i = 0; i < m_playbackDeviceCount; ++i) {
        list.append(QString::fromUtf8(m_playbackDeviceInfos[i].name));
    }
    return list;
}

void SoundEngine::restartAudioDevice(int deviceIndex, int sampleRate) {
    std::lock_guard<std::mutex> lock(locker);

    //On arrête et on détruit la carte son actuelle
    ma_device_uninit(&m_device);

    //On prépare la nouvelle configuration
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format   = ma_format_f32;
    deviceConfig.playback.channels = 2;
    deviceConfig.sampleRate        = sampleRate;
    deviceConfig.dataCallback      = data_callback;
    deviceConfig.pUserData         = this;

    //Choix du périphérique (Si index > 0, on pointe vers un périphérique précis)
    if (deviceIndex > 0 && deviceIndex <= (int)m_playbackDeviceCount) {
        // -1 car le périphérique 0 de notre liste est "Périphérique par défaut"
        deviceConfig.playback.pDeviceID = &m_playbackDeviceInfos[deviceIndex - 1].id;
    }

    //On redémarre le moteur audio
    if (ma_device_init(&m_context, &deviceConfig, &m_device) == MA_SUCCESS) {
        ma_device_start(&m_device);

        for (int i = 0; i < MAX_VOIX; ++i) {
            m_voices[i].V_enveloppe.configurate((float)sampleRate,
            m_instrumentActuel.I_attackTimeMs,
            m_instrumentActuel.I_releaseTimeMs,
            m_instrumentActuel.I_sustainInfinite ? 0.0f : m_instrumentActuel.I_sustainTimeMs);
        }
    }
}

//--FONCTION INSTRUMENT--//
Instrument Instrument::creerPresetDefaut(WaveType type) {
    Instrument inst;
    inst.I_waveform = type;
    inst.I_iD = "preset_" + QString::number(type);
    inst.I_isDefault = true; // Tous les presets créés ici sont des defaults
    inst.I_formatBits = 32;

    //Définition des volumes et de l'enveloppe selon l'instrument
    switch (type) {
    // ---LES ONDES CLASSIQUES---
    case WAVE_SINE:
    case WAVE_SAWTOOTH:
    case WAVE_SQUARE:
        inst.I_nom = (type == WAVE_SINE) ? "Sinusoïde (Pur)" :
                       (type == WAVE_SAWTOOTH) ? "Dent de Scie" :
                       (type == WAVE_SQUARE) ? "Onde Carrée" : "Triangulaire";

        // On met 100% du volume sur l'oscillateur 0, car Miniaudio va générer l'onde lui même
        for (int h = 0; h < 8; ++h) {
            inst.I_harmonicVolumes[h] = (h == 0) ? 1.0f : 0.0f;
        }

        inst.I_attackTimeMs = 15.0f;
        inst.I_releaseTimeMs = 150.0f;
        inst.I_sustainInfinite = true;
        break;

    // --- LES INSTRUMENTS DEFAULT ---
    case WAVE_ORGAN:
        inst.I_nom = "Orgue";
        inst.I_harmonicVolumes[0] = 1.0f; inst.I_harmonicVolumes[1] = 1.0f;
        inst.I_harmonicVolumes[2] = 1.0f; inst.I_harmonicVolumes[4] = 0.3f;
        inst.I_attackTimeMs = 5.0f;
        inst.I_releaseTimeMs = 50.0f;
        inst.I_sustainInfinite = true;
        break;

    case WAVE_EPIANO:
        inst.I_nom = "Piano Électrique";
        inst.I_harmonicVolumes[0] = 1.0f; inst.I_harmonicVolumes[1] = 0.8f; inst.I_harmonicVolumes[2] = 0.4f;
        inst.I_harmonicVolumes[3] = 0.1f; inst.I_harmonicVolumes[4] = 0.05f;
        inst.I_attackTimeMs = 5.0f;
        inst.I_releaseTimeMs = 400.0f;
        inst.I_sustainInfinite = false;
        inst.I_sustainTimeMs = 3000.0f;
        break;

    case WAVE_GRAND_PIANO:
        inst.I_nom = "Grand Piano";
        inst.I_harmonicVolumes[0] = 1.0f; inst.I_harmonicVolumes[1] = 0.50f; inst.I_harmonicVolumes[2] = 0.25f;
        inst.I_harmonicVolumes[3] = 0.15f; inst.I_harmonicVolumes[4] = 0.08f; inst.I_harmonicVolumes[5] = 0.04f;
        inst.I_harmonicVolumes[6] = 0.02f; inst.I_harmonicVolumes[7] = 0.01f;
        inst.I_attackTimeMs = 1.0f;
        inst.I_releaseTimeMs = 400.0f;
        inst.I_sustainInfinite = false;
        inst.I_sustainTimeMs = 4000.0f;
        break;

    case WAVE_MELANCOLIC_PIANO:
        inst.I_nom = "Piano Acoustisque";
        inst.I_harmonicVolumes[0] = 1.0f; inst.I_harmonicVolumes[1] = 0.6f; inst.I_harmonicVolumes[2] = 0.2f;
        inst.I_harmonicVolumes[3] = 0.05f; inst.I_harmonicVolumes[4] = 0.01f;
        inst.I_enableDetuning = true;
        inst.I_attackTimeMs = 15.0f;
        inst.I_releaseTimeMs = 500.0f;
        inst.I_sustainInfinite = false;
        inst.I_sustainTimeMs = 2500.0f;
        break;

    case WAVE_CUSTOM:
        inst.I_nom = "Custom";
        break;
    }

    //Normalisation pour éviter la saturation
    float sommeVolumes = 0.0f;
    for (int h = 0; h < 8; ++h) sommeVolumes += inst.I_harmonicVolumes[h];

    if (sommeVolumes > 0.0f) {
        for (int h = 0; h < 8; ++h) inst.I_harmonicVolumes[h] /= sommeVolumes;
    }

    return inst;
}

void SoundEngine::setReverbTime(int milliseconds)
{
    // À 48kHz, 1 milliseconde = 48 échantillons
    m_currentReverbSize = milliseconds * 48;

    // Sécurité pour ne pas déborder du tableau
    if (m_currentReverbSize > MAX_REVERB_BUFFER_SIZE) m_currentReverbSize = MAX_REVERB_BUFFER_SIZE;
    if (m_currentReverbSize < 1) m_currentReverbSize = 1;
}
