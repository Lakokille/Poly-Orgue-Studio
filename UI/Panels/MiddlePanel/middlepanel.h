#ifndef MIDDLEPANEL_H
#define MIDDLEPANEL_H

#include <QWidget>
#include <QFrame>
#include "notevisualizer.h"
#include "fallingnoteswidget.h"

//Panneau central de l'interface (Contient la eone de visualisation des notes)
class MiddlePanel : public QWidget {
    Q_OBJECT
public:
    explicit MiddlePanel(QWidget *parent = nullptr);

    //--GETTERS--//
    // Retourne le widget d'affichage de l'état des touches
    NoteVisualizer* getVisualizer() const { return m_noteVisualizer; }
    // Retourne le widget d'animation des notes tombantes
    FallingNotesWidget* getFallingNotesVisualizer() const { return m_fallingNotesVisualizer; }

    //--Visibilité--//

    // Affiche ou masque l'animation de partition (chute de notes)
    void SetFallingNoteVisualiserVisible(bool visible) { m_fallingNotesVisualizer->setVisible(visible); }

    // Affiche ou masque le clavier virtuel de pression
    void SetNoteVisualiserVisible(bool visible) { m_noteVisualizer->setVisible(visible); }

private:

    //--Composants graphiques--//

    // Widget gérant la partition défilante
    FallingNotesWidget *m_fallingNotesVisualizer;

    // Widget gérant l'indicateur des touches enfoncées
    NoteVisualizer *m_noteVisualizer;
};

#endif // MIDDLEPANEL_H
