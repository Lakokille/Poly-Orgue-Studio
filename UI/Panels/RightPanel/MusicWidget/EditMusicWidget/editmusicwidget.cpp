#include "EditMusicWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>

EditMusicWidget::EditMusicWidget(const MusicTrack &track, QWidget *parent)
    : QWidget(parent), m_currentTrack(track)
{
    // --- Configuration de la fenêtre ---
    setWindowTitle("Édition de la musique");
    resize(450, 350); // Fenêtre plus grande

    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    m_TabWidget = new QTabWidget(this);

    setupInfosTab();
    setupSettingsTab();
    setupTimelineTab();

    m_TabWidget->addTab(m_tabInfos, "📄 Informations");
    m_TabWidget->addTab(m_tabSettings, "⚙️ Paramètres"); // Logo modifié !
    m_TabWidget->addTab(m_tabTimeline, "⏱️ Timeline");

    mainLayout->addWidget(m_TabWidget);

    // --- BOUTONS VALIDER / ANNULER ---
    QHBoxLayout* bottomButtonsLayout = new QHBoxLayout();
    bottomButtonsLayout->addStretch(); // Pousse les boutons vers la droite

    m_CancelButton = new QPushButton("Annuler", this);
    m_ValidateButton = new QPushButton("Valider", this);

    // Style sympa pour le bouton valider
    m_ValidateButton->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 5px 15px;");
    m_CancelButton->setStyleSheet("padding: 5px 15px;");

    bottomButtonsLayout->addWidget(m_CancelButton);
    bottomButtonsLayout->addWidget(m_ValidateButton);

    mainLayout->addLayout(bottomButtonsLayout);

    // Connexions
    connect(m_ValidateButton, &QPushButton::clicked, this, &EditMusicWidget::onValidateClicked);
    connect(m_CancelButton, &QPushButton::clicked, this, &EditMusicWidget::onCancelClicked);
    connect(m_SelectInstrumentButton, &QPushButton::clicked, this, &EditMusicWidget::onSelectInstrumentClicked);

    initialiserInterface();
}

void EditMusicWidget::setupInfosTab()
{
    m_tabInfos = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(m_tabInfos);

    m_NameLabel = new QLabel("Nom de la musique :", this);
    m_NameText = new QLineEdit(this);

    m_DescriptionLabel = new QLabel("Description :", this);
    m_DescriptionText = new QTextEdit(this);

    layout->addWidget(m_NameLabel);
    layout->addWidget(m_NameText);
    layout->addWidget(m_DescriptionLabel);
    layout->addWidget(m_DescriptionText);
}

void EditMusicWidget::setupSettingsTab()
{
    m_tabSettings = new QWidget();
    QFormLayout* layout = new QFormLayout(m_tabSettings);

    // Bouton propre sans logo
    m_SelectInstrumentButton = new QPushButton("Choisir l'instrument", this);

    // Menu déroulant pour sélectionner un preset de mapping
    m_MappingPresetCombo = new QComboBox(this);

    m_FallingNoteCheckBox = new QCheckBox("Activer les Falling Notes", this);
    m_FallingNoteCheckBox->setChecked(true);

    m_ReverbTimeSpinBox = new QSpinBox(this);
    m_ReverbTimeSpinBox->setRange(100, 5000);
    m_ReverbTimeSpinBox->setValue(1200);
    m_ReverbTimeSpinBox->setSuffix(" ms");

    // Configuration du slider limité à 80
    m_ReverbPercentSlider = new QSlider(Qt::Horizontal, this);
    m_ReverbPercentSlider->setRange(0, 80);
    m_ReverbPercentSlider->setValue(30);

    // Label qui affiche le pourcentage en direct
    m_ReverbValueLabel = new QLabel("30%", this);
    m_ReverbValueLabel->setMinimumWidth(35); // Empêche le texte de trembler
    m_ReverbValueLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // On regroupe le slider et son texte sur la même ligne
    QHBoxLayout* sliderLayout = new QHBoxLayout();
    sliderLayout->addWidget(m_ReverbPercentSlider);
    sliderLayout->addWidget(m_ReverbValueLabel);

    // Configuration du slider de volume (0 à 100)
    m_VolumeSlider = new QSlider(Qt::Horizontal, this);
    m_VolumeSlider->setRange(0, 100);
    m_VolumeSlider->setValue(50); // Valeur par défaut

    m_VolumeValueLabel = new QLabel("50%", this);
    m_VolumeValueLabel->setMinimumWidth(35);
    m_VolumeValueLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    QHBoxLayout* volumeLayout = new QHBoxLayout();
    volumeLayout->addWidget(m_VolumeSlider);
    volumeLayout->addWidget(m_VolumeValueLabel);

    connect(m_VolumeSlider, &QSlider::valueChanged, this, &EditMusicWidget::onVolumeSliderChanged);
    connect(m_ReverbPercentSlider, &QSlider::valueChanged, this, &EditMusicWidget::onReverbSliderChanged);
    connect(m_MappingPresetCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EditMusicWidget::onPresetComboChanged);

    layout->addRow(m_SelectInstrumentButton);
    layout->addRow("Assigner les touches :", m_MappingPresetCombo);
    layout->addRow(m_FallingNoteCheckBox);
    layout->addRow(new QLabel("----------- Effets -----------"));
    layout->addRow("Temps de Réverbération :", m_ReverbTimeSpinBox);
    layout->addRow("Intensité Réverbération :", sliderLayout);
    layout->addRow("Volume initial :", volumeLayout);
}

void EditMusicWidget::setupTimelineTab()
{
    m_tabTimeline = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(m_tabTimeline);

    QHBoxLayout* buttonsLayout = new QHBoxLayout();

    m_RecordButton = new QPushButton("🔴 Record", this);
    m_RecordButton->setStyleSheet("color: white; background-color: #c0392b; font-weight: bold; border-radius: 5px; padding: 5px;");

    // Modification du bouton Nouvelle Note
    m_NewNotesButton = new QPushButton("+ Nouvelle Note", this);
    m_NewNotesButton->setStyleSheet("background-color: #2980b9; color: white; font-weight: bold; padding: 5px;");

    buttonsLayout->addWidget(m_RecordButton);
    buttonsLayout->addWidget(m_NewNotesButton);
    layout->addLayout(buttonsLayout);

    m_TimelineTable = new QTableWidget(0, 3, this);
    m_TimelineTable->setHorizontalHeaderLabels({"Touche", "Start (ms)", "Durée (ms)"});
    m_TimelineTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_TimelineTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_TimelineTable->setContextMenuPolicy(Qt::CustomContextMenu);

    layout->addWidget(m_TimelineTable);

    connect(m_RecordButton, &QPushButton::clicked, this, &EditMusicWidget::onRecordButtonClicked);
    connect(m_NewNotesButton, &QPushButton::clicked, this, &EditMusicWidget::onNewNoteButtonClicked);
    connect(m_TimelineTable, &QTableWidget::customContextMenuRequested, this, &EditMusicWidget::showTimelineContextMenu);
}

// ==========================================
// SLOTS ET LOGIQUE
// ==========================================

void EditMusicWidget::onReverbSliderChanged(int value)
{
    // Met à jour le texte à côté du slider
    m_ReverbValueLabel->setText(QString::number(value) + "%");
}

void EditMusicWidget::onValidateClicked()
{
    // 1. Sauvegarde des infos textes
    m_currentTrack.nom = m_NameText->text();
    m_currentTrack.description = m_DescriptionText->toPlainText();

    // 2. Sauvegarde des paramètres (Checkbox, Sliders...)
    m_currentTrack.hasFallingNotes = m_FallingNoteCheckBox->isChecked();

    QJsonObject leftObj;
    leftObj["volume"] = m_VolumeSlider->value();
    leftObj["reverbTime"] = m_ReverbTimeSpinBox->value();
    leftObj["reverb"] = m_ReverbPercentSlider->value();
    m_currentTrack.leftPanelSettings = leftObj;

    // 3. Sauvegarde de la TIMELINE
    sortTimeline();
    QJsonArray nouvellePartition;
    for(int i = 0; i < m_TimelineTable->rowCount(); ++i) {

        // On récupère la ComboBox de la cellule
        QComboBox* combo = qobject_cast<QComboBox*>(m_TimelineTable->cellWidget(i, 0));
        int touche = combo ? combo->currentData().toInt() : 0;

        // On récupère les textes des colonnes 1 et 2
        int start = m_TimelineTable->item(i, 1)->text().toInt();
        int duree = m_TimelineTable->item(i, 2)->text().toInt();

        QJsonObject noteObj;
        noteObj["touche"] = touche;
        noteObj["tempsDepartMs"] = start;
        noteObj["dureeMs"] = duree;
        nouvellePartition.append(noteObj);
    }
    m_currentTrack.partitionData = nouvellePartition;

    // 4. On envoie la musique mise à jour au programme principal !
    emit trackEdited(m_currentTrack);

    // 5. On ferme la fenêtre
    this->close();
}

void EditMusicWidget::onCancelClicked()
{
    // On ferme simplement la fenêtre
    this->close();
}

void EditMusicWidget::onNewNoteButtonClicked()
{
    int row = m_TimelineTable->rowCount();
    m_TimelineTable->insertRow(row);

    // 1. On crée une ComboBox spécifiquement pour CETTE ligne du tableau
    QComboBox *comboLigne = new QComboBox();
    for(int i = 0; i < 6; ++i) {
        // On affiche "Touche 1", mais on stocke la valeur 'i' (0 à 5) en cache
        comboLigne->addItem("Touche " + QString::number(i + 1), i);
    }

    // 2. On insère la ComboBox DANS la cellule (colonne 0)
    m_TimelineTable->setCellWidget(row, 0, comboLigne);

    // 3. On remplit les autres colonnes avec des valeurs par défaut
    m_TimelineTable->setItem(row, 1, new QTableWidgetItem("0"));   // Start
    m_TimelineTable->setItem(row, 2, new QTableWidgetItem("500")); // Durée
}

void EditMusicWidget::showTimelineContextMenu(const QPoint &pos)
{
    int ligneCliquee = m_TimelineTable->rowAt(pos.y());
    QMenu contextMenu(this);

    QAction *actionNew = new QAction("+ Ajouter une note", this);
    connect(actionNew, &QAction::triggered, this, &EditMusicWidget::onNewNoteButtonClicked);
    contextMenu.addAction(actionNew);

    QAction *actionSort = new QAction("⏱️ Trier chronologiquement", this);
    connect(actionSort, &QAction::triggered, this, &EditMusicWidget::sortTimeline);
    contextMenu.addAction(actionSort);

    if (ligneCliquee >= 0) {
        m_TimelineTable->selectRow(ligneCliquee);

        QAction *actionDelete = new QAction("🗑️ Supprimer la note", this);
        connect(actionDelete, &QAction::triggered, this, &EditMusicWidget::onDeleteNoteClicked);
        contextMenu.addAction(actionDelete);
    }

    contextMenu.addSeparator();

    // Suppression de l'émoticône
    QAction *actionClear = new QAction("Tout supprimer", this);
    connect(actionClear, &QAction::triggered, this, &EditMusicWidget::onClearTimelineClicked);
    contextMenu.addAction(actionClear);

    contextMenu.exec(m_TimelineTable->viewport()->mapToGlobal(pos));
}

void EditMusicWidget::onDeleteNoteClicked()
{
    int row = m_TimelineTable->currentRow();
    if (row >= 0) {
        m_TimelineTable->removeRow(row);
    }
}

void EditMusicWidget::onClearTimelineClicked()
{
    m_TimelineTable->setRowCount(0);
}

void EditMusicWidget::onRecordButtonClicked()
{
    m_isRecording = !m_isRecording; // On inverse l'état

    if (m_isRecording) {
        // --- ON DÉMARRE L'ENREGISTREMENT ---
        m_RecordButton->setText("🛑 Stop Record");
        m_RecordButton->setStyleSheet("color: white; background-color: #2c3e50; font-weight: bold; border-radius: 5px; padding: 5px;");

        m_activeNotesStart.clear(); // On vide les touches en attente
        m_recordTimer.start();      // 3, 2, 1, Partez !

    } else {
        // --- ON ARRÊTE L'ENREGISTREMENT ---
        m_RecordButton->setText("🔴 Record");
        m_RecordButton->setStyleSheet("color: white; background-color: #c0392b; font-weight: bold; border-radius: 5px; padding: 5px;");

        // Si l'utilisateur arrête l'enregistrement alors qu'il a encore les doigts sur les touches :
        qint64 endTime = m_recordTimer.elapsed();
        for (auto it = m_activeNotesStart.begin(); it != m_activeNotesStart.end(); ++it) {
            ajouterNoteEnregistree(it.key(), it.value(), endTime - it.value());
        }
        m_activeNotesStart.clear();

        // On trie automatiquement la timeline à la fin pour que ce soit propre !
        sortTimeline();
    }
}


void EditMusicWidget::sortTimeline()
{
    // 1. On crée une petite structure temporaire pour stocker chaque ligne
    struct LigneNote {
        int touche;
        int start;
        int duree;
    };
    QList<LigneNote> listeNotes;

    // 2. On lit tout le tableau et on sauvegarde les données
    for(int i = 0; i < m_TimelineTable->rowCount(); ++i) {
        QComboBox* combo = qobject_cast<QComboBox*>(m_TimelineTable->cellWidget(i, 0));
        int touche = combo ? combo->currentData().toInt() : 0;
        int start = m_TimelineTable->item(i, 1)->text().toInt();
        int duree = m_TimelineTable->item(i, 2)->text().toInt();

        listeNotes.append({touche, start, duree});
    }

    // 3. On trie mathématiquement la liste (du Start le plus petit au plus grand)
    std::sort(listeNotes.begin(), listeNotes.end(), [](const LigneNote& a, const LigneNote& b) {
        return a.start < b.start;
    });

    // 4. On vide le tableau et on le redessine trié au propre !
    m_TimelineTable->setRowCount(0);

    for(const LigneNote& note : listeNotes) {
        int row = m_TimelineTable->rowCount();
        m_TimelineTable->insertRow(row);

        // On remet la ComboBox
        QComboBox *comboLigne = new QComboBox();
        for(int i = 0; i < 6; ++i) {
            comboLigne->addItem("Touche " + QString::number(i + 1), i);
        }
        comboLigne->setCurrentIndex(note.touche);
        m_TimelineTable->setCellWidget(row, 0, comboLigne);

        // On remet les valeurs de temps
        m_TimelineTable->setItem(row, 1, new QTableWidgetItem(QString::number(note.start)));
        m_TimelineTable->setItem(row, 2, new QTableWidgetItem(QString::number(note.duree)));
    }
}

void EditMusicWidget::mettreAJourListePresets(const QStringList& nomsPresets)
{
    m_MappingPresetCombo->blockSignals(true);
    m_MappingPresetCombo->clear();
    m_MappingPresetCombo->addItems(nomsPresets);
    m_MappingPresetCombo->blockSignals(false);
}

void EditMusicWidget::onPresetComboChanged(int index)
{
    if (index >= 0) {
        // On demande au programme principal de nous envoyer les notes de ce preset
        emit demandeDonneesPreset(index);
    }
}

void EditMusicWidget::appliquerMappingPreset(const QList<QList<NoteAssignee>>& donneesPreset)
{
    QJsonArray mappingGlobalArray;

    // 1. On parcourt les 6 touches (le tableau principal)
    for (const QList<NoteAssignee>& listeNotesTouche : std::as_const(donneesPreset)) {

        QJsonArray notesPourCetteToucheArray;

        // 2. On parcourt les notes assignées à cette touche spécifique
        for (const NoteAssignee& note : std::as_const(listeNotesTouche)) {
            QJsonObject noteObj;
            noteObj["nom"] = note.nom;
            noteObj["frequence"] = note.frequence;

            notesPourCetteToucheArray.append(noteObj);
        }

        // 3. On ajoute le tableau des notes de cette touche au tableau global
        mappingGlobalArray.append(notesPourCetteToucheArray);
    }

    // 4. On met à jour la structure de la musique en cours avec le format JSON final
    // (Assure-toi que ta structure MusicTrack attend bien un "mappingSettings" ou "mapping" ici)
    m_currentTrack.mappingSettings = mappingGlobalArray;

    qDebug() << "Mapping mis à jour et converti en JSON dans la piste actuelle !";
}

void EditMusicWidget::initialiserInterface() {
    if (!m_currentTrack.nom.isEmpty()) {
        // --- Infos de base ---
        m_NameText->setText(m_currentTrack.nom);
        m_DescriptionText->setPlainText(m_currentTrack.description);

        QJsonObject instObj = m_currentTrack.instrumentSettings;
        if (!instObj.isEmpty() && instObj.contains("nom")) {
            // On remet le nom de l'instrument sur le bouton !
            m_SelectInstrumentButton->setText(instObj["nom"].toString() + " (cliquer pour modifier)");
        } else {
            m_SelectInstrumentButton->setText("Choisir l'instrument");
        }

        // --- Réglages d'effets ---
        QJsonObject leftObj = m_currentTrack.leftPanelSettings;
        if (!leftObj.isEmpty()) {
            m_ReverbTimeSpinBox->setValue(leftObj["reverbTime"].toInt(1200));
            m_ReverbPercentSlider->setValue(leftObj["reverb"].toInt(30));
            m_ReverbValueLabel->setText(QString::number(leftObj["reverb"].toInt(30)) + "%");
            m_VolumeSlider->setValue(leftObj["volume"].toInt(50));
            m_VolumeValueLabel->setText(QString::number(leftObj["volume"].toInt(50)) + "%");
        }

        m_FallingNoteCheckBox->setChecked(m_currentTrack.hasFallingNotes);

        // --- Remplissage de la Timeline ---
        m_TimelineTable->setRowCount(0); // On vide le tableau par sécurité

        for (const QJsonValue& val : std::as_const(m_currentTrack.partitionData)) { // Utilise std::as_const sur Qt 6
            QJsonObject noteObj = val.toObject();
            int toucheIndex = noteObj["touche"].toInt();
            int startMs = noteObj["tempsDepartMs"].toInt();
            int dureeMs = noteObj["dureeMs"].toInt();

            int row = m_TimelineTable->rowCount();
            m_TimelineTable->insertRow(row);

            // On recrée la ComboBox pour cette ligne
            QComboBox *comboLigne = new QComboBox();
            for(int i = 0; i < 6; ++i) {
                comboLigne->addItem("Touche " + QString::number(i + 1), i);
            }
            comboLigne->setCurrentIndex(toucheIndex);
            m_TimelineTable->setCellWidget(row, 0, comboLigne);

            // On remplit les temps
            m_TimelineTable->setItem(row, 1, new QTableWidgetItem(QString::number(startMs)));
            m_TimelineTable->setItem(row, 2, new QTableWidgetItem(QString::number(dureeMs)));
        }
    }
}

void EditMusicWidget::onSelectInstrumentClicked()
{
    // On demande au programme principal d'ouvrir la bibliothèque
    emit demandeChoixInstrument();
}

void EditMusicWidget::appliquerInstrument(const Instrument& inst)
{
    // 1. Mise à jour visuelle du bouton (comme demandé)
    // On met le nom en gras ou en évidence, suivi de l'indication d'édition
    m_SelectInstrumentButton->setText(inst.I_nom + " (cliquer pour modifier)");

    // Style optionnel pour que le bouton soit plus "pro" après sélection
    m_SelectInstrumentButton->setStyleSheet("text-align: left; padding: 5px; font-weight: bold;");

    // 2. SAUVEGARDE RÉELLE : On remplit l'objet instrumentSettings de la track
    QJsonObject instObj;
    instObj["iD"] = inst.I_iD;
    instObj["nom"] = inst.I_nom;
    instObj["waveform"] = static_cast<int>(inst.I_waveform);

    QJsonArray harmArray;
    for (int i = 0; i < 8; ++i) {
        harmArray.append(inst.I_harmonicVolumes[i]);
    }
    instObj["harmonics"] = harmArray;

    instObj["attackTimeMs"] = inst.I_attackTimeMs;
    instObj["releaseTimeMs"] = inst.I_releaseTimeMs;
    instObj["sustainTimeMs"] = inst.I_sustainTimeMs;
    instObj["sustainInfinite"] = inst.I_sustainInfinite;
    instObj["enableDetuning"] = inst.I_enableDetuning;

    //On l'enregistre dans la mémoire de l'éditeur
    m_currentTrack.instrumentSettings = instObj;
}

void EditMusicWidget::onNoteEvent(int indexTouche, bool estPresse)
{
    // Si on n'est pas en train d'enregistrer, on ignore tout
    if (!m_isRecording) return;

    qint64 currentTime = m_recordTimer.elapsed();

    if (estPresse) {
        // La touche est enfoncée : on note l'heure de départ
        if (!m_activeNotesStart.contains(indexTouche)) {
            m_activeNotesStart.insert(indexTouche, currentTime);
        }
    } else {
        // La touche est relâchée : on calcule la durée et on l'ajoute au tableau !
        if (m_activeNotesStart.contains(indexTouche)) {
            qint64 startTime = m_activeNotesStart.value(indexTouche);
            int duree = currentTime - startTime;

            if (duree > 0) { // Sécurité pour éviter les notes fantômes
                ajouterNoteEnregistree(indexTouche, startTime, duree);
            }

            m_activeNotesStart.remove(indexTouche); // On a fini avec cette touche
        }
    }
}

void EditMusicWidget::ajouterNoteEnregistree(int touche, int startMs, int dureeMs)
{
    int row = m_TimelineTable->rowCount();
    m_TimelineTable->insertRow(row);

    QComboBox *comboLigne = new QComboBox();
    for(int i = 0; i < 6; ++i) {
        comboLigne->addItem("Touche " + QString::number(i + 1), i);
    }
    comboLigne->setCurrentIndex(touche);
    m_TimelineTable->setCellWidget(row, 0, comboLigne);

    m_TimelineTable->setItem(row, 1, new QTableWidgetItem(QString::number(startMs)));
    m_TimelineTable->setItem(row, 2, new QTableWidgetItem(QString::number(dureeMs)));
}

void EditMusicWidget::onVolumeSliderChanged(int value) {
    m_VolumeValueLabel->setText(QString::number(value) + "%");
}
