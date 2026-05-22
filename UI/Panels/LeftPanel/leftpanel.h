#ifndef LEFTPANEL_H
#define LEFTPANEL_H

#include <QWidget>
#include <QDial>
#include <QComboBox>
#include <QSlider>
#include <QList>
#include <QLabel>

//Classe gérant le contrôle du panneau de gauche (Volume, Octave, Réverbération)
class LeftPanel : public QWidget
{
    Q_OBJECT
public:
    explicit LeftPanel(QWidget *parent = nullptr);

    // --- Visibilité ---

    // Affiche ou masque le bloc volume
    void setVolumeVisible(bool visible) { m_volumeContainer->setVisible(visible); }

    // Affiche ou masque le bloc des performances (octave, réverbération)
    void setPerformanceVisible(bool visible) { m_performanceContainer->setVisible(visible); }

    //--GETTERS--//
    int getVolumeValue() const { return m_volumeDial->value(); }
    int getOctaveShift() const { return m_octaveSlider->value(); }
    int getReverbValue() const { return m_reverbSlider->value(); }
    int getReverbTimeValue() const { return m_timeSlider->value();}

    //--SETTERS--//
    void setVolumeValue(int val) { m_volumeDial->setValue(val); }
    void setOctaveShift(int val) { m_octaveSlider->setValue(val); }
    void setReverbValue(int val) { m_reverbSlider->setValue(val); }
    void setReverbTimeValue(int val) { m_timeSlider->setValue(val); }

signals:
    // Changement de la valeur du widget de volume
    void volumeChanged(int value);

    // Changement du décalage d'octave
    void octaveChanged(int shift);

    // Changement de l'intensité de la réverbération
    void reverbChanged(int value);

    // Changement de la durée de la réverbération
    void ReverbtimeChanged(int milliseconds);

private slots:
    // Actualise le texte affichant l'octave actuelle
    void updateOctaveLabel(int value);

    // Actualise le texte du pourcentage de réverbération
    void updateReverbLabel(int value);

    // Actualise le texte de la durée de réverbération
    void updateReverbTimeLabel(int value);

private:
    // --- Conteneurs graphiques ---
    QWidget *m_volumeContainer;
    QWidget *m_performanceContainer;

    // --- Composants d'interface ---

    // Cadran de volume principal
    QDial *m_volumeDial;

    // Contrôles d'octave shifter
    QSlider *m_octaveSlider;
    QLabel *m_octaveValueLabel;

    // Contrôles de l'intensité de réverbération
    QSlider *m_reverbSlider;
    QLabel *m_reverbValueLabel;

    // Contrôles du temps de réverbération
    QSlider *m_timeSlider;
    QLabel *m_timeValueLabel;
};

#endif // LEFTPANEL_H
