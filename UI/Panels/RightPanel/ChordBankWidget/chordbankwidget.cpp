#include "ChordBankWidget.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <cmath>

ChordBankWidget::ChordBankWidget(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QHBoxLayout *controlsLayout = new QHBoxLayout();

    // 1. Sélection de la Note Fondamentale
    m_comboRootNote = new QComboBox(this);
    QStringList notes = {"Do", "Do#", "Ré", "Ré#", "Mi", "Fa", "Fa#", "Sol", "Sol#", "La", "La#", "Si"};
    m_comboRootNote->addItems(notes);

    // 2. Sélection de l'Octave
    m_spinOctave = new QSpinBox(this);
    m_spinOctave->setRange(0, 8);
    m_spinOctave->setValue(3); // Octave 3 par défaut (milieu du clavier)
    m_spinOctave->setPrefix("Octave ");

    // 3. Sélection du Type d'Accord
    m_comboChordType = new QComboBox(this);
    // On cache les intervalles en demi-tons dans la "Data" de la ComboBox !
    // Ex: Majeur = Fondamentale (+0), Tierce Majeure (+4), Quinte (+7)
    m_comboChordType->addItem("Majeur", QList<QVariant>{0, 4, 7});
    m_comboChordType->addItem("Mineur", QList<QVariant>{0, 3, 7});
    m_comboChordType->addItem("Majeur 7", QList<QVariant>{0, 4, 7, 11});
    m_comboChordType->addItem("Mineur 7", QList<QVariant>{0, 3, 7, 10});
    m_comboChordType->addItem("Quinte", QList<QVariant>{0, 7});
    m_comboChordType->addItem("Diminué", QList<QVariant>{0, 3, 6});

    controlsLayout->addWidget(m_comboRootNote);
    controlsLayout->addWidget(m_spinOctave);
    controlsLayout->addWidget(m_comboChordType);

    // 4. Boutons Play et Ajouter
    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    m_btnPlay = new QPushButton("▶ Pré-écouter", this);
    m_btnPlay->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold;");

    m_btnAdd = new QPushButton("+ Ajouter au Mapping", this);
    m_btnAdd->setStyleSheet("background-color: #2980b9; color: white; font-weight: bold;");

    buttonsLayout->addWidget(m_btnPlay);
    buttonsLayout->addWidget(m_btnAdd);

    QLabel *labelTitre = new QLabel("<h2>Générateur d'Accords</h2>", this);
    labelTitre->setAlignment(Qt::AlignCenter); // C'est cette ligne qui fait la magie !
    mainLayout->addWidget(labelTitre);

    //DESCRIPTIOn
    QLabel *labelDescription = new QLabel("<b>Astuce :</b> Choissisez un accord puis cliquez sur + pour l'assigner à une touche.", this);
    labelDescription->setStyleSheet("color: gray; font-size: 11px;");
    mainLayout->addWidget(labelDescription);

    // 3. Les layouts des contrôles et des boutons
    mainLayout->addLayout(controlsLayout);
    mainLayout->addLayout(buttonsLayout);

    // Connexions
    connect(m_btnPlay, &QPushButton::clicked, this, &ChordBankWidget::onPlayClicked);
    connect(m_btnAdd, &QPushButton::clicked, this, &ChordBankWidget::onAddClicked);
}

void ChordBankWidget::onPlayClicked()
{
    // On génère l'accord et on crie au logiciel de le jouer !
    emit previewChordRequested(generateCurrentChord());
}

void ChordBankWidget::onAddClicked()
{
    // On génère l'accord et on l'envoie à la fenêtre parente pour l'ajouter
    emit addChordRequested(generateCurrentChord());
}

QList<NoteAssignee> ChordBankWidget::generateCurrentChord() const
{
    QList<NoteAssignee> chordNotes;

    int rootIndex = m_comboRootNote->currentIndex(); // 0 pour Do, 1 pour Do#...
    int octave = m_spinOctave->value();
    QString rootName = m_comboRootNote->currentText();
    QString typeName = m_comboChordType->currentText();

    // On récupère les intervalles cachés dans la ComboBox
    QList<QVariant> intervals = m_comboChordType->currentData().toList();

    for (const QVariant& intervalVar : intervals) {
        int interval = intervalVar.toInt();

        // Calcul du décalage d'octave si l'accord dépasse le Si (index 11)
        int noteAbsolue = rootIndex + interval;
        int noteOctave = octave + (noteAbsolue / 12);
        int noteIndexFinal = noteAbsolue % 12;

        // On crée la note
        NoteAssignee note;
        // On génère un beau nom automatique (Ex: "Do3 (Maj)")
        // NOUVELLE LIGNE (Format "Do 4", "Mi 5", etc.) :
        note.nom = QString("%1 %2").arg(m_comboRootNote->itemText(noteIndexFinal)).arg(noteOctave);
        note.frequence = calculateFrequency(noteIndexFinal, noteOctave);

        chordNotes.append(note);
    }

    return chordNotes;
}

float ChordBankWidget::calculateFrequency(int noteIndex, int octave) const
{
    // Formule universelle : f = 440 * 2^((n - 57) / 12)
    // Où n est le nombre de demi-tons absolu depuis Do0.
    // Le La4 (A4) est à la 4ème octave, index 9. Son "n" absolu est 57.

    int nAbsolu = (octave * 12) + noteIndex;
    return 440.0f * std::pow(2.0f, (nAbsolu - 57) / 12.0f);
}

void ChordBankWidget::resetValeursParDefaut()
{
    // 1. Remet la note fondamentale au premier choix (index 0, par exemple "Do" ou "C")
    m_comboRootNote->setCurrentIndex(0);

    // 2. Remet le type d'accord au premier choix (index 0, par exemple "Majeur")
    m_comboChordType->setCurrentIndex(0);

    // 3. Remet l'octave à 0
    // (Note : si dans ta logique musicale l'octave par défaut est plutôt 3 ou 4,
    // n'hésite pas à remplacer le 0 par 4 !)
    m_spinOctave->setValue(0);
}
