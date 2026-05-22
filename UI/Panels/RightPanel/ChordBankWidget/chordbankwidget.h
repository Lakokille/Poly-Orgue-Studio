#ifndef CHORDBANKWIDGET_H
#define CHORDBANKWIDGET_H

#include <QWidget>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QList>
#include <QString>
#include "PresetWidget.h"

//Widget de génération et de prévisualisation d'accords musicaux
class ChordBankWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChordBankWidget(QWidget *parent = nullptr);

    // Réinitialise l'interface à ses valeurs d'origine
    void resetValeursParDefaut();

signals:
    // Demande la lecture audio de l'accord configuré
    void previewChordRequested(const QList<NoteAssignee>& notesAccord);

    // Demande l'assignation de l'accord à la touche actuellement ciblée
    void addChordRequested(const QList<NoteAssignee>& notesAccord);

private slots:
    // Déclenche le signal de prévisualisation
    void onPlayClicked();

    // Déclenche le signal d'ajout
    void onAddClicked();

private:
    // --- Composants d'interface ---
    QComboBox *m_comboRootNote;
    QSpinBox  *m_spinOctave;
    QComboBox *m_comboChordType;

    QPushButton *m_btnPlay;
    QPushButton *m_btnAdd;

    // Construit la liste des notes en fonction des paramètres sélectionnés
    QList<NoteAssignee> generateCurrentChord() const;

    // Calcule la fréquence en Hertz d'une note selon son index et son octave
    float calculateFrequency(int noteIndex, int octave) const;
};

#endif // CHORDBANKWIDGET_H
