#include "InstrumentEditor.h"

//Initialise l'interface graphique de l'éditeur d'instrument
InstrumentEditor::InstrumentEditor(const Instrument& instrument, QWidget *parent)
    : QDialog(parent), m_instrumentOriginal(instrument)
{
    setWindowTitle("Paramètres de l'instrument");
    resize(450, 550);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    //Section Informations
    QGroupBox *groupInfo = new QGroupBox("Informations", this);
    QFormLayout *formNom = new QFormLayout(groupInfo);

    m_nomEdit = new QLineEdit(instrument.I_nom, this);
    formNom->addRow("Nom de l'instrument :", m_nomEdit);

    mainLayout->addWidget(groupInfo);

    //Section Timbre & Effets
    QGroupBox *groupTimbre = new QGroupBox("Timbre & Effets", this);
    QFormLayout *formTimbre = new QFormLayout(groupTimbre);

    m_detuningCheck = new QCheckBox("Activer le Detuning", this);
    m_detuningCheck->setChecked(instrument.I_enableDetuning);
    m_detuningCheck->setToolTip("Désaccorde légèrement les voix pour créer un son plus riche et plus naturel.");

    m_formatCombo = new QComboBox(this);
    m_formatCombo->addItem("32 bits (HQ)", 32);
    m_formatCombo->addItem("16 bits (CD)", 16);
    m_formatCombo->addItem("8 bits (Retro)", 8);
    m_formatCombo->setCurrentIndex(m_formatCombo->findData(instrument.I_formatBits));

    formTimbre->addRow("Detuning :", m_detuningCheck);
    formTimbre->addRow("Format :", m_formatCombo);
    mainLayout->addWidget(groupTimbre);

    //Section Enveloppe
    QGroupBox *groupEnv = new QGroupBox("Enveloppe Dynamique", this);
    QFormLayout *formEnv = new QFormLayout(groupEnv);

    m_attackEdit = new QDoubleSpinBox(this);
    m_attackEdit->setRange(0.0, 5000.0);
    m_attackEdit->setSuffix(" ms");
    m_attackEdit->setValue(instrument.I_attackTimeMs);

    m_releaseEdit = new QDoubleSpinBox(this);
    m_releaseEdit->setRange(0.0, 5000.0);
    m_releaseEdit->setSuffix(" ms");
    m_releaseEdit->setValue(instrument.I_releaseTimeMs);

    m_sustainCheck = new QCheckBox("Sustain Infini (Note Maintenue)", this);
    m_sustainCheck->setChecked(instrument.I_sustainInfinite);

    m_sustainTimeEdit = new QSpinBox(this);
    m_sustainTimeEdit->setRange(0, 10000);
    m_sustainTimeEdit->setSuffix(" ms");
    m_sustainTimeEdit->setValue(instrument.I_sustainTimeMs);
    m_sustainTimeEdit->setDisabled(instrument.I_sustainInfinite);

    connect(m_sustainCheck, &QCheckBox::toggled, this, &InstrumentEditor::onSustainToggled);

    formEnv->addRow("Attaque :", m_attackEdit);
    formEnv->addRow("Release :", m_releaseEdit);
    formEnv->addRow(m_sustainCheck);
    formEnv->addRow("Durée du Sustain :", m_sustainTimeEdit);
    mainLayout->addWidget(groupEnv);

    //Section Harmoniques
    QGroupBox *groupHarmo = new QGroupBox("Éditeur d'Harmoniques", this);
    QVBoxLayout *layoutHarmo = new QVBoxLayout(groupHarmo);

    QLabel *infoHarmo = new QLabel("<i>Ajustez le volume de chaque harmonique (Min: 0.0, Max: 1.0)</i>", this);
    layoutHarmo->addWidget(infoHarmo);

    // Boutons de contrôle du nombre d'harmoniques
    QHBoxLayout *harmoBtnLayout = new QHBoxLayout();
    QPushButton *btnMoins = new QPushButton("-", this);
    QPushButton *btnPlus = new QPushButton("+", this);
    harmoBtnLayout->addWidget(btnMoins);
    harmoBtnLayout->addWidget(btnPlus);
    layoutHarmo->addLayout(harmoBtnLayout);

    connect(btnMoins, &QPushButton::clicked, this, &InstrumentEditor::retirerHarmonique);
    connect(btnPlus, &QPushButton::clicked, this, &InstrumentEditor::ajouterHarmonique);

    // Initialisation des 8 champs (cachés par défaut)
    for (int i = 0; i < 8; ++i) {
        m_lignesHarmoniques[i] = new QWidget(this);
        QHBoxLayout *ligneLayout = new QHBoxLayout(m_lignesHarmoniques[i]);
        ligneLayout->setContentsMargins(0, 0, 0, 0);

        QLabel *lbl = new QLabel(QString("Harmonique %1 :").arg(i + 1), this);
        m_valeursHarmoniques[i] = new QDoubleSpinBox(this);
        m_valeursHarmoniques[i]->setRange(0.0, 1.0);
        m_valeursHarmoniques[i]->setSingleStep(0.05);
        m_valeursHarmoniques[i]->setValue(instrument.I_harmonicVolumes[i]);

        ligneLayout->addWidget(lbl);
        ligneLayout->addWidget(m_valeursHarmoniques[i]);
        layoutHarmo->addWidget(m_lignesHarmoniques[i]);

        // Calcule combien d'harmoniques sont actuellement utilisées par cet instrument
        if (instrument.I_harmonicVolumes[i] > 0.0f) {
            m_nombreHarmoniquesVisibles = i + 1;
        }
    }

    // Affiche uniquement les lignes nécessaires
    for (int i = 0; i < 8; ++i) {
        m_lignesHarmoniques[i]->setVisible(i < m_nombreHarmoniquesVisibles);
    }

    mainLayout->addWidget(groupHarmo);

    //Bouton de validation
    m_btnApply = new QPushButton("Appliquer", this);
    m_btnApply->setStyleSheet("background-color: #2980b9; color: white; font-weight: bold; padding: 8px;");
    mainLayout->addWidget(m_btnApply);

    connect(m_btnApply, &QPushButton::clicked, this, &InstrumentEditor::appliquerModifications);
}

//Verrouille/Déverrouille le champ "Sustain" selon la case coché
void InstrumentEditor::onSustainToggled(bool checked) {
    m_sustainTimeEdit->setDisabled(checked);
}

//Affiche le champ de réglage de l'harmonique supérieure (Max 8)
void InstrumentEditor::ajouterHarmonique() {
    if (m_nombreHarmoniquesVisibles < 8) {
        m_lignesHarmoniques[m_nombreHarmoniquesVisibles]->setVisible(true);
        m_nombreHarmoniquesVisibles++;
    }
}

//Masque et réinitialise à zéro l'harmonique supérieure
void InstrumentEditor::retirerHarmonique() {
    if (m_nombreHarmoniquesVisibles > 1) {
        m_nombreHarmoniquesVisibles--;
        m_lignesHarmoniques[m_nombreHarmoniquesVisibles]->setVisible(false);
        m_valeursHarmoniques[m_nombreHarmoniquesVisibles]->setValue(0.0);
    }
}

//Construit le nouvel objet Instrument et l'envoie au système
void InstrumentEditor::appliquerModifications() {

    // Création d'une copie pour conserver les données (ID, isDefault, Waveform de base)
    Instrument nouveau = m_instrumentOriginal;

    // Écrasement avec les nouvelles données de l'interface
    nouveau.I_nom = m_nomEdit->text();
    nouveau.I_enableDetuning = m_detuningCheck->isChecked();
    nouveau.I_formatBits = m_formatCombo->currentData().toInt();
    nouveau.I_attackTimeMs = m_attackEdit->value();
    nouveau.I_releaseTimeMs = m_releaseEdit->value();
    nouveau.I_sustainInfinite = m_sustainCheck->isChecked();
    nouveau.I_sustainTimeMs = m_sustainTimeEdit->value();

    for (int i = 0; i < 8; ++i) {
        nouveau.I_harmonicVolumes[i] = m_valeursHarmoniques[i]->value();
    }

    // Transmission de l'instrument modifié
    emit instrumentApplique(nouveau);

    accept();
}
