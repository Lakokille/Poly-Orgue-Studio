#include "MiddlePanel.h"
#include <QVBoxLayout>
#include <QLabel>

//Initialise la zone centrale d'animation
MiddlePanel::MiddlePanel(QWidget *parent) : QWidget(parent)
{
    //Configuration de la structure
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QLabel *titre = new QLabel("<h3>Visualisation</h3>", this);
    titre->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titre);

    //Instanciation des moteurs visuels

    // Moteur d'animation de la partition défilante
    // Initialisé pour 6 faisceaux lasers
    m_fallingNotesVisualizer = new FallingNotesWidget(6, this);

    // Clavier virtuel (L'indicateur visuel des lasers physiquement coupés)
    m_noteVisualizer = new NoteVisualizer(6, this);

    //Assemblage

    // - L'animation prend 10/11 de l'espace
    // - Les touches prennent 1/11 de l'espace vertical
    mainLayout->addWidget(m_fallingNotesVisualizer, 10);
    mainLayout->addWidget(m_noteVisualizer, 1);
}
