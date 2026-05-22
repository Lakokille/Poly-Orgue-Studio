#ifndef EDITMUSICWIDGET_H
#define EDITMUSICWIDGET_H

#include <QWidget>
#include <QTabWidget>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QCheckBox>
#include <QSpinBox>
#include <QSlider>
#include <QComboBox>
#include <QMenu>
#include <QAction>
#include <QElapsedTimer>
#include <QMap>
#include <presetwidget.h>
#include <musicwidget.h>
#include <fallingnoteswidget.h>
#include <Synthetiseur.h>

//Fenêtre d'édition d'une piste musicale
class EditMusicWidget : public QWidget
{
    Q_OBJECT

public:
    // Initialise l'éditeur avec une piste (vide par défaut)
    explicit EditMusicWidget(const MusicTrack &track = MusicTrack(), QWidget *parent = nullptr);

private slots:
    // --- Gestion de la Timeline ---
    void onRecordButtonClicked();
    void onNewNoteButtonClicked();
    void showTimelineContextMenu(const QPoint &pos);
    void onDeleteNoteClicked();
    void onClearTimelineClicked();
    void sortTimeline();

    // --- Paramètres audio ---
    void onReverbSliderChanged(int value);
    void onSelectInstrumentClicked();
    void onVolumeSliderChanged(int value);

    // --- Validation et Presets ---
    void onValidateClicked();
    void onCancelClicked();
    void onPresetComboChanged(int index);

public slots:
    // --- Mises à jour externes de l'interface ---
    void mettreAJourListePresets(const QStringList& nomsPresets);
    void appliquerInstrument(const Instrument& inst);
    void appliquerMappingPreset(const QList<QList<NoteAssignee>>& donneesPreset);

    // Capture une frappe pendant l'enregistrement
    void onNoteEvent(int indexTouche, bool estPresse);

signals:
    // Requête pour obtenir les données complètes d'un preset ciblé
    void demandeDonneesPreset(int indexPreset);

    // Renvoie la piste mise à jour au gestionnaire principal
    void trackEdited(const MusicTrack& updatedTrack);

    // Requête pour ouvrir la bibliothèque d'instruments
    void demandeChoixInstrument();

private:
    QTabWidget* m_TabWidget;

    // Données de la piste actuellement modifiée
    MusicTrack m_currentTrack;

    // Pré-remplit les champs de l'interface si la musique contient déjà des données
    void initialiserInterface();

    //--Informations--//
    QWidget* m_tabInfos;
    QLabel* m_NameLabel;
    QLineEdit* m_NameText;
    QLabel* m_DescriptionLabel;
    QTextEdit* m_DescriptionText;

    //--Paramètres--//
    QWidget* m_tabSettings;
    QPushButton* m_SelectInstrumentButton;
    QComboBox* m_MappingPresetCombo;
    QCheckBox* m_FallingNoteCheckBox;
    QSlider* m_VolumeSlider;
    QLabel* m_VolumeValueLabel;

    QLabel* m_ReverbTimeLabel;
    QSpinBox* m_ReverbTimeSpinBox;
    QLabel* m_ReverbPercentLabel;
    QSlider* m_ReverbPercentSlider;
    QLabel* m_ReverbValueLabel;

    //--Timeline--//
    QWidget* m_tabTimeline;
    QPushButton* m_RecordButton;
    QPushButton* m_NewNotesButton;
    QTableWidget* m_TimelineTable;

    //--Moteur d'enregistrement--//
    bool m_isRecording = false;
    QElapsedTimer m_recordTimer;

    // Mémorise l'instant de déclenchement de chaque touche
    QMap<int, qint64> m_activeNotesStart;

    // Insère une note capturée directement dans la partition
    void ajouterNoteEnregistree(int touche, int startMs, int dureeMs);

    //Boutons principaux
    QPushButton* m_ValidateButton;
    QPushButton* m_CancelButton;

    //Construction de l'interface
    void setupInfosTab();
    void setupSettingsTab();
    void setupTimelineTab();
};

#endif // EDITMUSICWIDGET_H
