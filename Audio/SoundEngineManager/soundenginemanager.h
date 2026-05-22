#ifndef SOUNDENGINEMANAGER_H
#define SOUNDENGINEMANAGER_H

#include <QObject>
#include <QByteArray>
#include <QList>
#include "Synthetiseur.h"
#include <QTimer>

//Classe permettant de gérer la liste des notes stockés ainsi que le moteur de son
class SoundEngineManager : public QObject
{
    Q_OBJECT

public:
    //Constructeur et destructeur
    explicit SoundEngineManager(QObject *parent = nullptr);
    ~SoundEngineManager();

    //--GETTERS--//
    QList<Instrument> getTousLesInstruments() const { return m_bibliotheque; }
    int getIndexInstrumentActuel() const { return m_indexActuel; }
    Instrument getInstrumentActuel() const { return m_bibliotheque[m_indexActuel]; }
    QStringList getAudioDevices() { return m_moteurAudio.getAvailableAudioDevices(); }
    QList<Instrument> getInstrumentsPersonnalises() const;

    //Fonction pour manipuler les instruments
    void ajouterNouvelInstrument();
    void supprimerInstrument(int index);
    void resetInstrumentDefaut(int index);
    void supprimerInstrumentsPersonnalises();

public slots:

    //Fonction que s'éxécute à chaque fois que le port série envoie des données
    void onDataReceived(const QByteArray &data);

    //Fonction permettant de définir le gain du moteur audio interne
    void setVolume(int value);

    //Fonction permettant de définir la durée de réverbération (appel la fonction du moteur audio)
    void setReverbTime(int milliseconds) { m_moteurAudio.setReverbTime(milliseconds); }

    //Recevoir le nouveau mapping de fréquences depuis l'UI
    void updateMapping(int index, const QList<float> &frequences);

    //Fonction qui reçois l'index de l'instrument sélectionné
    void selectionnerInstrument(int index);

    //Fonction qui reçois l'instrument modifié après valider et applique les modifications
    void modifierInstrumentActuel(const Instrument& instrumentModifie);
    //Similaire mais avec un index à renseigner si on ne connait pas l'index actuel.
    void modifierInstrument(int index, const Instrument& instrumentModifie);

    void applyAudioSettings(int deviceIndex, int sampleRate) {
        m_moteurAudio.restartAudioDevice(deviceIndex, sampleRate);
    }
    void jouerPreview(const QList<float>& frequences);

    void setGlobalOctave(int shift);
    void setGlobalReverb(int percent);

    void chargerInstrumentProjet(const Instrument& instRestaure);

signals:
    void noteStateChanged(int index, bool active);

private:

    //Instance du moteur audio
    SoundEngine m_moteurAudio;

    //Variable qui permet de retenir l'état précédent des touches (utile pour l'affiche et l'enregistrement)
    bool m_etatPrecedent[6] = {false, false, false, false, false, false};

    // Une liste globale qui contient 6 sous-listes de fréquences (6 listes = une pour chaque touche).
    QList<QList<float>> m_mappings;

    //Fonctions de jeu audio
    void jouerAccord(int index);
    void arreterAccord(int index);

    //Fonction appelé à l'initialisation qui connait les instruments par défaut et qui les initialise
    void chargerInstrumentsParDefaut();

    QList<Instrument> m_bibliotheque; //Le tableau d'instrument
    int m_indexActuel;                // L'instrument actuellement sélectionné
};

#endif
