#include "SoundEngineManager.h"
#include <QDebug>
#include <QString>

SoundEngineManager::SoundEngineManager(QObject *parent) : QObject(parent)
{
    //On prépare les 6 emplacements
    for(int i = 0; i < 6; ++i) m_mappings.append(QList<float>());

    //Default Value
    m_mappings[0].append(261.63f); // Touche 1 : Do
    m_mappings[1].append(293.66f); // Touche 2 : Ré
    m_mappings[2].append(329.63f); // Touche 3 : Mi
    m_mappings[3].append(349.23f); // Touche 4 : Fa
    m_mappings[4].append(392.00f); // Touche 5 : Sol
    m_mappings[5].append(440.00f); // Touche 5 : La

    m_moteurAudio.start();

    chargerInstrumentsParDefaut();
    m_indexActuel = 0;
    m_moteurAudio.appliquerInstrument(m_bibliotheque[m_indexActuel]);
}

// Implémentation du slot de mise à jour
void SoundEngineManager::updateMapping(int index, const QList<float> &frequences)
{
    if (index >= 0 && index < 6) {
        m_mappings[index] = frequences; // On remplace l'ancienne liste par la nouvelle
    }
}

void SoundEngineManager::jouerAccord(int index)
{
    if (index < 0 || index >= 6) return;

    // On récupère la liste des notes pour cette touche
    const QList<float> &notes = m_mappings[index];

    // On demande au moteur audio de jouer chaque note de la liste
    for (float freq : notes) {
        m_moteurAudio.playNote(freq);
    }
}

void SoundEngineManager::arreterAccord(int index)
{
    if (index < 0 || index >= 6) return;

    const QList<float> &notes = m_mappings[index];

    // On arrête chaque note
    for (float freq : notes) {
        m_moteurAudio.stopNote(freq);
    }
}

SoundEngineManager::~SoundEngineManager()
{
}

void SoundEngineManager::onDataReceived(const QByteArray &data)
{
    //On nettoie la ligne reçue, on enlève les espaces et les sauts de ligne
    QString message = QString::fromUtf8(data).trimmed();

    //On vérifie qu'on a bien 6 caractères (Trame en XXXXXX)
    if(message.length() == 6) {

        //On boucle sur nos 6 touches
        for(int i = 0; i < 6; i++) {
            bool estPresse = (message[i] == '0'); // Vrai si c'est '0'

            if(estPresse != m_etatPrecedent[i]) {

                if(estPresse) {
                    jouerAccord(i);
                } else {
                    arreterAccord(i);
                }

                emit noteStateChanged(i, estPresse);

                //Mise à jour de la mémoire pour cette touche
                m_etatPrecedent[i] = estPresse;
            }
        }
    }
}

void SoundEngineManager::setVolume(int value) {

    // On ramène la valeur entre 0.0 et 1.0
    float valLineaire = static_cast<float>(value) / 100.0f;

    // On applique une courbe cubique pour simuler une exponentielle et donc un volume en log.
    float volumeAudioTaper = std::pow(valLineaire, 3.0f);

    // On envoie au moteur
    m_moteurAudio.setGlobalGain(volumeAudioTaper);

    qDebug() << "Bouton:" << value << "% -> Gain Linéaire:" << valLineaire << " | Gain Audio Taper:" << volumeAudioTaper;
}

void SoundEngineManager::chargerInstrumentsParDefaut() {
    // On vide la bibliothèque
    m_bibliotheque.clear();

    // On définit la liste des types d'ondes par défaut que l'on veut dans notre bibliothèque
    QList<WaveType> typesACharger = {
        WAVE_SINE,
        WAVE_SQUARE,
        WAVE_SAWTOOTH,
        WAVE_ORGAN,
        WAVE_EPIANO,
        WAVE_GRAND_PIANO,
        WAVE_MELANCOLIC_PIANO
    };

    // On boucle sur chaque type pour générer l'objet Instrument correspondant
    for (WaveType type : typesACharger)
    {
        Instrument inst = Instrument::creerPresetDefaut(type);
        m_bibliotheque.append(inst);
    }
}

void SoundEngineManager::selectionnerInstrument(int index) {
    //On vérifie que l'index existe dans le tableau
    if (index >= 0 && index < m_bibliotheque.size()) {
        m_indexActuel = index;
        // On envoie la configuration au moteur audio
        m_moteurAudio.appliquerInstrument(m_bibliotheque[m_indexActuel]);
    }
}

void SoundEngineManager::ajouterNouvelInstrument() {
    Instrument inst;
    inst.I_nom = "Nouvel Instrument Custom";
    inst.I_waveform = WAVE_CUSTOM;
    inst.I_isDefault = false;

    m_bibliotheque.append(inst);
}

void SoundEngineManager::supprimerInstrument(int index) {
    if (index >= 0 && index < m_bibliotheque.size()) {
        //On ne supprime que si ce n'est pas un default
        if (!m_bibliotheque[index].I_isDefault) {
            m_bibliotheque.removeAt(index);

            // Si on vient de supprimer l'instrument qu'on était en train de jouer, on repasse au 1er
            if (m_indexActuel == index) {
                selectionnerInstrument(0);
            } else if (m_indexActuel > index) {
                m_indexActuel--; // Décale l'index actuel pour compenser le trou
            }
        }
    }
}

void SoundEngineManager::resetInstrumentDefaut(int index) {
    if (index >= 0 && index < m_bibliotheque.size()) {
        if (m_bibliotheque[index].I_isDefault) {
            // On écrase l'instrument actuel par une version par défault
            WaveType typeOriginal = m_bibliotheque[index].I_waveform;
            m_bibliotheque[index] = Instrument::creerPresetDefaut(typeOriginal);

            // Si on était en train de le jouer, on met à jour le moteur audio
            if (m_indexActuel == index) {
                m_moteurAudio.appliquerInstrument(m_bibliotheque[index]);
            }
        }
    }
}

void SoundEngineManager::modifierInstrumentActuel(const Instrument& instrumentModifie) {
    // On met à jour l'instrument dans notre tableau
    m_bibliotheque[m_indexActuel] = instrumentModifie;

    // On indique au moteur audio d'appliquer les changements
    m_moteurAudio.appliquerInstrument(m_bibliotheque[m_indexActuel]);
}

void SoundEngineManager::modifierInstrument(int index, const Instrument& instrumentModifie) {
    if (index >= 0 && index < m_bibliotheque.size()) {
        //On met à jour la sauvegarde dans la bibliothèque
        m_bibliotheque[index] = instrumentModifie;

        //Si c'est l'instrument qu'on est en train de jouer, on met à jour le moteur
        if (m_indexActuel == index) {
            m_moteurAudio.appliquerInstrument(instrumentModifie);
        }
    }
}

void SoundEngineManager::jouerPreview(const QList<float>& frequences)
{
    //On lance toutes les notes de l'accord
    for (float freq : frequences) {
        m_moteurAudio.playNote(freq);
    }

    //On programme l'arrêt automatique dans 1500 ms
    QTimer::singleShot(1500, this, [=]() {
        for (float freq : frequences) {
            m_moteurAudio.stopNote(freq);
        }
    });
}

void SoundEngineManager::setGlobalOctave(int shift) {
    m_moteurAudio.setOctaveShift(shift);
}

void SoundEngineManager::setGlobalReverb(int percent) {
    // On transmet la valeur convertie (0-80 -> 0.0-0.8)
    m_moteurAudio.setReverbAmount(percent);
}

void SoundEngineManager::chargerInstrumentProjet(const Instrument& instRestaure)
{
    // CAS 1 : C'est une onde de base (Sine, Square, Piano usine...)
    if (instRestaure.I_isDefault) {
        // On cherche lequel c'est dans notre bibliothèque
        for (int i = 0; i < m_bibliotheque.size(); ++i) {
            if (m_bibliotheque[i].I_isDefault && m_bibliotheque[i].I_waveform == instRestaure.I_waveform) {
                // On remplace ses paramètres par ceux sauvegardés et on le sélectionne
                m_bibliotheque[i] = instRestaure;
                selectionnerInstrument(i);
                return; // On s'arrête là
            }
        }
    }

    // CAS 2 : C'est un instrument Custom
    // On l'ajoute comme un nouvel instrument à la fin de notre liste mémoire
    m_bibliotheque.append(instRestaure);

    // On sélectionne ce nouvel instrument
    selectionnerInstrument(m_bibliotheque.size() - 1);
}

void SoundEngineManager::supprimerInstrumentsPersonnalises()
{
    // On parcourt la liste à l'envers (TRÈS IMPORTANT quand on supprime des éléments d'une liste)
    for (int i = m_bibliotheque.size() - 1; i >= 0; --i) {

        // Si l'instrument n'est pas un instrument par défaut (donc c'est un custom)
        if (!m_bibliotheque[i].I_isDefault) {
            m_bibliotheque.removeAt(i); // On le supprime de la liste !
        }
    }

    // Par sécurité, on s'assure que l'instrument actuellement sélectionné
    // redevient bien le premier de la liste (le Grand Piano par exemple)
    selectionnerInstrument(0);
}

QList<Instrument> SoundEngineManager::getInstrumentsPersonnalises() const
{
    QList<Instrument> listeCustom;
    for (const Instrument& inst : m_bibliotheque) { // Ou le nom de ta liste d'instruments
        if (!inst.I_isDefault) {
            listeCustom.append(inst);
        }
    }
    return listeCustom;
}
