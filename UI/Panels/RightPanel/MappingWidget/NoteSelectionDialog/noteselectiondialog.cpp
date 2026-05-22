#include "noteselectiondialog.h"
#include <QLabel>
#include <QFormLayout>
#include <QMessageBox>
#include <qmath.h>

// =================================================================
// IMPLÉMENTATION DE PIANO WIDGET (Le clavier visuel interactif)
// =================================================================

PianoWidget::PianoWidget(int startOctave, int numOctaves, QWidget *parent)
    : QWidget(parent)
{
    // Dimensions des touches (en pixels)
    int wWidth = 40;   // Largeur touche blanche
    int wHeight = 160; // Hauteur touche blanche
    int bWidth = 26;   // Largeur touche noire
    int bHeight = 100; // Hauteur touche noire

    // On définit la taille minimale pour que la QScrollArea sache quand afficher la barre de défilement
    setMinimumSize(numOctaves * 7 * wWidth, wHeight);

    // Définition des notes de la gamme (Index par rapport au Do)
    QStringList nomsBlancs = {"Do", "Ré", "Mi", "Fa", "Sol", "La", "Si"};
    int indicesBlancs[] = {0, 2, 4, 5, 7, 9, 11};

    QStringList nomsNoirs = {"Do#", "Ré#", "", "Fa#", "Sol#", "La#"};
    int indicesNoirs[] = {1, 3, -1, 6, 8, 10}; // -1 correspond à l'absence de touche noire entre Mi et Fa

    // Décalage en pixels des touches noires pour les centrer entre les touches blanches
    int bOffsets[] = {27, 67, -1, 147, 187, 227};

    // Boucle de génération des octaves
    for (int i = 0; i < numOctaves; ++i) {
        int octave = startOctave + i;
        int xOctave = i * 7 * wWidth; // Position de départ de l'octave courante

        // 1. Génération des touches blanches (Fond)
        for (int w = 0; w < 7; ++w) {
            QPushButton *btn = new QPushButton(QString("%1\n%2").arg(nomsBlancs[w]).arg(octave), this);
            btn->setGeometry(xOctave + (w * wWidth), 0, wWidth, wHeight);

            // Style CSS pour ressembler à un piano
            btn->setStyleSheet(
                "QPushButton { "
                "   background-color: white; color: black; border: 1px solid #999; "
                "   text-align: bottom; padding-bottom: 5px; font-size: 10px; "
                "}"
                "QPushButton:hover { background-color: #e0e0e0; }"
                "QPushButton:pressed { background-color: #cccccc; }"
                );

            float freq = calculerFrequence(indicesBlancs[w], octave);
            QString nomNote = QString("%1 %2").arg(nomsBlancs[w]).arg(octave);

            // Envoi du signal quand on clique
            connect(btn, &QPushButton::clicked, [=]() {
                emit noteClicked(nomNote, freq);
            });
        }

        // 2. Génération des touches noires (Par-dessus)
        for (int b = 0; b < 6; ++b) {
            if (indicesNoirs[b] == -1) continue; // On saute l'espace entre Mi et Fa

            QPushButton *btn = new QPushButton(this);
            btn->setGeometry(xOctave + bOffsets[b], 0, bWidth, bHeight);

            btn->setStyleSheet(
                "QPushButton { "
                "   background-color: black; border: 1px solid black; "
                "   border-bottom-left-radius: 4px; border-bottom-right-radius: 4px; "
                "}"
                "QPushButton:hover { background-color: #333333; }"
                "QPushButton:pressed { background-color: #555555; }"
                );

            // TRÈS IMPORTANT : Force la touche noire à s'afficher par-dessus les touches blanches
            btn->raise();

            float freq = calculerFrequence(indicesNoirs[b], octave);
            QString nomNote = QString("%1 %2").arg(nomsNoirs[b]).arg(octave);

            connect(btn, &QPushButton::clicked, [=]() {
                emit noteClicked(nomNote, freq);
            });
        }
    }
}

float PianoWidget::calculerFrequence(int indexNoteDansOctave, int octave) {
    // Calcul de la fréquence basé sur la norme (La 4 = 440 Hz)
    // Le "La" est à l'index 9 dans notre octave (Do=0, Do#=1... La=9)
    int demiTonsParRapportAuLa4 = (octave - 4) * 12 + (indexNoteDansOctave - 9);
    return 440.0 * qPow(2.0, demiTonsParRapportAuLa4 / 12.0);
}


// =================================================================
// IMPLÉMENTATION DE LA FENÊTRE DE SÉLECTION (Dialog)
// =================================================================

// =================================================================
// IMPLÉMENTATION DE LA FENÊTRE DE SÉLECTION (Dialog)
// =================================================================

NoteSelectionDialog::NoteSelectionDialog(const QList<NoteAssignee>& notesActuelles, QWidget *parent)
    : QDialog(parent), m_notes(notesActuelles)
{
    setWindowTitle("Configuration des notes de la touche");

    // 1. CORRECTION : On enlève le resize(750, 450);

    // 2. CORRECTION : On ne met PAS 'this' ici !
    QHBoxLayout *mainLayout = new QHBoxLayout();
    QTabWidget *tabs = new QTabWidget(this);

    // --- ONGLET 1 : PIANO SLIDER ---
    QWidget *pianoContainer = new QWidget();
    QVBoxLayout *pLayout = new QVBoxLayout(pianoContainer);

    QScrollArea *scrollArea = new QScrollArea(this);
    PianoWidget *piano = new PianoWidget(2, 5);

    scrollArea->setWidget(piano);
    scrollArea->setFixedHeight(190);

    QLabel *lblInfoPiano = new QLabel("<b>Cliquez sur les touches du piano</b> pour ajouter des notes.\n"
                                      "(Vous pouvez ajouter plusieurs notes pour former un accord)");

    pLayout->addWidget(lblInfoPiano);
    pLayout->addWidget(scrollArea);
    pLayout->addStretch();

    connect(piano, &PianoWidget::noteClicked, this, &NoteSelectionDialog::onPianoNoteClicked);

    // --- ONGLET 2 : CUSTOM ---
    QWidget *customTab = new QWidget();
    QFormLayout *fLayout = new QFormLayout(customTab);

    m_inputNomCustom = new QLineEdit();
    m_inputNomCustom->setPlaceholderText("Ex: Do 4");

    m_inputFreqCustom = new QDoubleSpinBox();
    m_inputFreqCustom->setRange(20.0, 10000.0);
    m_inputFreqCustom->setValue(440.0);
    m_inputFreqCustom->setSuffix(" Hz");

    QPushButton *addCustomBtn = new QPushButton("Ajouter cette note manuellement");
    connect(addCustomBtn, &QPushButton::clicked, this, &NoteSelectionDialog::ajouterNoteCustom);

    fLayout->addRow("Nom de la note :", m_inputNomCustom);
    fLayout->addRow("Fréquence exacte :", m_inputFreqCustom);
    fLayout->addWidget(addCustomBtn);

    tabs->addTab(pianoContainer, "🎹 Clavier Piano");
    tabs->addTab(customTab, "⚙️ Paramètres Avancés");

    // --- PARTIE DROITE : LISTE DES NOTES ACTIVES ---
    QVBoxLayout *rightLayout = new QVBoxLayout();
    m_listeAffichage = new QListWidget();

    QPushButton *btnDelete = new QPushButton("Retirer la sélection", this);
    btnDelete->setStyleSheet("color: #c0392b");
    connect(btnDelete, &QPushButton::clicked, this, &NoteSelectionDialog::retirerNoteSelectionnee);

    //Création du bouton "Tout supprimer"
    QPushButton *btnClearAll = new QPushButton("Tout supprimer", this);
    btnClearAll->setStyleSheet("color: #c0392b; font-weight:bold;");
    connect(btnClearAll, &QPushButton::clicked, this, &NoteSelectionDialog::toutSupprimer);

    rightLayout->addWidget(new QLabel("<b>Notes assignées :</b>"));
    rightLayout->addWidget(m_listeAffichage);
    rightLayout->addWidget(btnDelete);
    rightLayout->addWidget(btnClearAll); // On l'ajoute tout en bas

    // --- BOUTONS GLOBAUX (OK / Annuler) ---
    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    // --- ASSEMBLAGE FINAL ---
    mainLayout->addWidget(tabs, 6);
    mainLayout->addLayout(rightLayout, 4);

    // 3. CORRECTION : C'est le finalLayout qui est le maître (on lui donne 'this')
    QVBoxLayout *finalLayout = new QVBoxLayout(this);
    finalLayout->addLayout(mainLayout);
    finalLayout->addWidget(buttonBox);

    // 4. CORRECTION : On demande à la fenêtre de mouler parfaitement son contenu
    adjustSize();

    actualiserListeAffichage();
}

// =================================================================
// LOGIQUE DE LA BOÎTE DE DIALOGUE (Les Slots)
// =================================================================

void NoteSelectionDialog::onPianoNoteClicked(QString nom, float freq) {
    if (m_notes.size() >= 6) {
        QMessageBox::warning(this, "Limite atteinte", "Vous ne pouvez pas assigner plus de 6 notes à une touche.");
        return;
    }
    m_notes.append({nom, freq});
    actualiserListeAffichage();
}

void NoteSelectionDialog::ajouterNoteCustom() {
    if (m_notes.size() >= 6) {
        QMessageBox::warning(this, "Limite atteinte", "Vous ne pouvez pas assigner plus de 6 notes à une touche.");
        return;
    }

    QString nom = m_inputNomCustom->text();
    if (nom.isEmpty()) {
        nom = "Custom";
    }

    m_notes.append({nom, static_cast<float>(m_inputFreqCustom->value())});
    m_inputNomCustom->clear(); // On nettoie la case après ajout
    actualiserListeAffichage();
}

void NoteSelectionDialog::retirerNoteSelectionnee() {
    int row = m_listeAffichage->currentRow();
    if (row >= 0 && row < m_notes.size()) {
        m_notes.removeAt(row);
        actualiserListeAffichage();
    }
}

void NoteSelectionDialog::actualiserListeAffichage() {
    m_listeAffichage->clear();
    for (const NoteAssignee& n : m_notes) {
        // Affiche la note et sa fréquence avec 1 chiffre après la virgule
        m_listeAffichage->addItem(QString("%1 (%2 Hz)").arg(n.nom).arg(n.frequence, 0, 'f', 1));
    }
}

QList<NoteAssignee> NoteSelectionDialog::getNotesChoisies() const {
    return m_notes;
}

void NoteSelectionDialog::toutSupprimer() {
    m_notes.clear(); // On vide complètement la liste des notes
    actualiserListeAffichage(); // On rafraîchit l'affichage
}
