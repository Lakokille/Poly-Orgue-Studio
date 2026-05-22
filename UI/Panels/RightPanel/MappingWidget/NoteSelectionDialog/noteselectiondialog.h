#ifndef NOTESELECTIONDIALOG_H
#define NOTESELECTIONDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTabWidget>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QScrollArea>
#include "presetwidget.h" // Pour NoteAssignee

//Widget représentant un clavier de piano
class PianoWidget : public QWidget {
    Q_OBJECT
public:
    explicit PianoWidget(int startOctave, int numOctaves, QWidget *parent = nullptr);

signals:
    // Émis lorsqu'une touche du piano est cliquée
    void noteClicked(QString nom, float freq);

private:
    // Calcule la fréquence en Hertz selon la position et l'octave
    float calculerFrequence(int indexNoteDansOctave, int octave);
};

//Fenêtre de dialogue pour l'ajout et l'édition de notes ou d'accords
class NoteSelectionDialog : public QDialog {
    Q_OBJECT
public:
    explicit NoteSelectionDialog(const QList<NoteAssignee>& notesActuelles, QWidget *parent = nullptr);

    //--GETTERS--//
    // Retourne la liste finale des notes validées par l'utilisateur
    QList<NoteAssignee> getNotesChoisies() const;

private slots:
    // Ajoute à la liste la note cliquée sur le piano virtuel
    void onPianoNoteClicked(QString nom, float freq);

    // Ajoute une note avec une fréquence définie manuellement
    void ajouterNoteCustom();

    // Vide l'intégralité de la liste en cours
    void toutSupprimer();

    // Retire uniquement la note surlignée dans la liste visuelle
    void retirerNoteSelectionnee();

    // Met à jour l'affichage de l'interface après une modification
    void actualiserListeAffichage();

private:
    // Liste des notes actuellement configurées pour cette touche
    QList<NoteAssignee> m_notes;

    // --- Composants d'interface ---
    QListWidget *m_listeAffichage;
    QLineEdit *m_inputNomCustom;
    QDoubleSpinBox *m_inputFreqCustom;
};

#endif // NOTESELECTIONDIALOG_H
