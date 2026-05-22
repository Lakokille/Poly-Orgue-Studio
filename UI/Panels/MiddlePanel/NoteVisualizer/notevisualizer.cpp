#include "NoteVisualizer.h"

NoteVisualizer::NoteVisualizer(int numNotes, QWidget *parent)
    : QWidget(parent), m_numNotes(numNotes)
{
    // On initialise toutes nos notes à "false" (éteintes)
    m_noteStates.resize(numNotes, false);

    // On force la barre à avoir une hauteur correcte
    setMinimumHeight(60);
}

void NoteVisualizer::setNoteActive(int index, bool active) {
    if (index >= 0 && index < m_numNotes) {
        // On ne redessine que si l'état a vraiment changé
        if (m_noteStates[index] != active) {
            m_noteStates[index] = active;

            // update() demande à Qt de relancer paintEvent() dès qu'il a le temps
            update();
        }
    }
}

// C'est ici que le pinceau entre en action !
void NoteVisualizer::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event); // On dit au compilateur qu'on n'utilise pas l'event pour éviter un warning

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing); // Lisse les bords pour que ce soit joli

    int spacing = 5; // Espace de 5 pixels entre chaque rectangle

    // Calcul de la largeur d'une touche pour qu'elles prennent toute la place disponible
    float w = (static_cast<float>(width()) - (m_numNotes + 1) * spacing) / m_numNotes;
    float h = height() - 10; // On laisse 5px de marge en haut et en bas

    for (int i = 0; i < m_numNotes; ++i)
    {
        // Position X du rectangle courant
        float x = spacing + i * (w + spacing);
        QRectF rect(x, 5, w, h);

        // Si la note est allumée (true), on prend du vert vif, sinon du gris foncé
        QColor color = m_noteStates[i] ? QColor("#00FF00") : QColor("#333333");

        painter.setBrush(color);
        painter.setPen(Qt::NoPen); // On enlève la bordure noire par défaut

        // On dessine le rectangle avec des bords légèrement arrondis (4px)
        painter.drawRoundedRect(rect, 4, 4);
    }
}
