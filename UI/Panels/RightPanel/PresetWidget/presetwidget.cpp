#include "presetwidget.h"

//Au niveau de l'interface on va d'abord avoir la description en haut, puis les 6 boutons pour les presets
//Un affiché par défaut, les autres initialisé avec des valeurs par défaut
//A droite du dernier preset ajouté on aura un bouton bouton plus qui disparait quand on a le nombre maximal de preset
//Les preset survolé s'afficheront d'une couleuir et le sélectionné actuel d'une autre couleur.
#include "PresetWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QAction>
#include <QInputDialog>

#include <QShortcut>
#include <QKeySequence>

PresetWidget::PresetWidget(QWidget *parent) : QWidget(parent)
{
    // --- 1. CONFIGURATION DU LAYOUT PRINCIPAL ---
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // Titre de la section
    QLabel *m_title = new QLabel("<h2>Sélection pré-réglage</h2>", this);
    m_title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_title);

    // Description en haut
    m_LabelDescription = new QLabel("<b>Astuce :</b> Clic gauche = Sélectionner | Clic droit = Renommer / Supprimer", this);
    m_LabelDescription->setStyleSheet("color: gray; font-size: 11px;");
    mainLayout->addWidget(m_LabelDescription);

    // Layout horizontal pour les boutons
    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    // --- 2. CRÉATION DES BOUTONS DE PRESETS ---
    for (int i = 0; i < MAX_PRESETS; ++i)
    {
        m_PresetButtons[i] = new QPushButton(this);
        m_PresetButtons[i]->setVisible(false); // Cachés par défaut

        // Autorise le déclenchement d'un menu sur un clic droit
        m_PresetButtons[i]->setContextMenuPolicy(Qt::CustomContextMenu);

        // Connexion au clic gauche (Sélectionner)
        connect(m_PresetButtons[i], &QPushButton::clicked, this, [=]() {
            m_IdSelected = i;
            emit presetSelected(i);
            updateUI();
        });

        QShortcut *shortcut = new QShortcut(QKeySequence(QString::number(i + 1)), this);

        connect(shortcut, &QShortcut::activated, this, [=]() {
            // Si l'utilisateur appuie sur "3" mais qu'il n'y a que 2 presets, on ignore
            if (i < m_ActiveCount) {
                m_IdSelected = i;
                emit presetSelected(i);
                updateUI();
            }
        });

        // Connexion au clic droit (Menu Contextuel)
        connect(m_PresetButtons[i], &QPushButton::customContextMenuRequested, this, [=](const QPoint &pos) {
            // Optionnel : on sélectionne automatiquement le preset sur lequel on fait un clic droit
            m_IdSelected = i;
            emit presetSelected(i);
            updateUI();


            // Création du menu
            QMenu menu(this);
            QAction *renameAct = menu.addAction("Renommer");
            QAction *deleteAct = menu.addAction("Supprimer");

            // Affichage du menu à la position de la souris
            QAction *selectedAction = menu.exec(m_PresetButtons[i]->mapToGlobal(pos));

            if (selectedAction == renameAct) renamePreset();
            if (selectedAction == deleteAct) deletePreset();
        });

        buttonsLayout->addWidget(m_PresetButtons[i]);
    }

    //Description du raccourci
    m_LabelDescription = new QLabel("<b>Astuce :</b> Touches 1,2,3,4,5,6 = Sélection de l'accord ", this);
    m_LabelDescription->setStyleSheet("color: gray; font-size: 11px;");
    mainLayout->addWidget(m_LabelDescription);

    // --- 3. BOUTON "PLUS" ---
    m_ButtonPlus = new QPushButton("+", this);
    m_ButtonPlus->setFixedSize(30, 30);
    connect(m_ButtonPlus, &QPushButton::clicked, this, &PresetWidget::addPreset);
    buttonsLayout->addWidget(m_ButtonPlus);

    // Un "ressort" pour pousser le bouton Plus et les presets vers la gauche
    buttonsLayout->addStretch();

    // --- 4. BOUTONS SAUVEGARDER / OUVRIR ---
    m_ButtonSave = new QPushButton("💾 Sauvegarder", this);
    m_ButtonOpen = new QPushButton("📂 Ouvrir", this);

    connect(m_ButtonSave, &QPushButton::clicked, this, &PresetWidget::saveRequested);
    connect(m_ButtonOpen, &QPushButton::clicked, this, &PresetWidget::openRequested);

    //Ajout d'un layout en dessous des boutons
    QHBoxLayout *FileLayout = new QHBoxLayout;
    FileLayout->addWidget(m_ButtonOpen);
    FileLayout->addWidget(m_ButtonSave);

    mainLayout->addLayout(buttonsLayout);
    mainLayout->addLayout(FileLayout);

    // --- 5. INITIALISATION ---

    // 1. On crée le premier preset (Preset 1)
    addPreset();

    // 2. On remplit le Preset 1 avec les notes par défaut
    // Rappel : m_Presets[0].m_MappingTouches est une QList de 6 QList<NoteAssignee>

    // Touche 1 : Do 4
    m_Presets[0].m_MappingTouches[0].append({"Do 4", 261.63f});

    // Touche 2 : Ré 4
    m_Presets[0].m_MappingTouches[1].append({"Ré 4", 293.66f});

    // Touche 3 : Mi 4
    m_Presets[0].m_MappingTouches[2].append({"Mi 4", 329.63f});

    // Touche 4 : Fa 4
    m_Presets[0].m_MappingTouches[3].append({"Fa 4", 349.23f});

    // Touche 5 : Sol 4
    m_Presets[0].m_MappingTouches[4].append({"Sol 4", 392.00f});

    // Touche 6 : La 4
    m_Presets[0].m_MappingTouches[5].append({"La 4", 440.00f});

    // On s'assure que l'ID sélectionné est bien le 0 (déjà fait normalement dans addPreset)
    m_IdSelected = 0;

    updateUI();
}


// ==========================================================
// LOGIQUE DES DONNÉES
// ==========================================================

QList<QList<NoteAssignee>> PresetWidget::getMappingData(int presetId) const
{
    if (presetId >= 0 && presetId < m_ActiveCount) {
        return m_Presets[presetId].m_MappingTouches;
    }
    return QList<QList<NoteAssignee>>();
}

void PresetWidget::onMappingChanged(const QList<QList<NoteAssignee>>& newData)
{
    if (m_IdSelected >= 0 && m_IdSelected < m_ActiveCount) {
        m_Presets[m_IdSelected].m_MappingTouches = newData;
    }
}


// ==========================================================
// LOGIQUE DE L'INTERFACE (SLOTS)
// ==========================================================

void PresetWidget::addPreset()
{
    if (m_ActiveCount < MAX_PRESETS) {
        int id = m_ActiveCount;
        m_Presets[id].m_PresetId = id;
        m_Presets[id].m_Name = QString("Preset %1").arg(id + 1);

        // --- CORRECTION : On prépare les 6 "tiroirs" (un par touche) ---
        m_Presets[id].m_MappingTouches.clear();
        for(int i = 0; i < 6; ++i) {
            m_Presets[id].m_MappingTouches.append(QList<NoteAssignee>());
        }

        m_ActiveCount++;

        if (m_IdSelected == -1) {
            m_IdSelected = 0;
            emit presetSelected(m_IdSelected);
        }

        updateUI();
    }
}

void PresetWidget::deletePreset()
{
    // Règle de sécurité : on garde toujours au moins 1 preset
    if (m_ActiveCount <= 1) return;

    // On décale tous les presets situés après celui qu'on supprime vers la gauche
    for (int i = m_IdSelected; i < m_ActiveCount - 1; ++i) {
        m_Presets[i] = m_Presets[i + 1];
        m_Presets[i].m_PresetId = i; // On met à jour l'ID interne
    }

    m_ActiveCount--;

    // Si on a supprimé le dernier de la liste, on recule la sélection
    if (m_IdSelected >= m_ActiveCount) {
        m_IdSelected = m_ActiveCount - 1;
    }

    emit presetSelected(m_IdSelected);

    updateUI();
}

void PresetWidget::renamePreset()
{
    if (m_IdSelected < 0 || m_IdSelected >= m_ActiveCount) return;

    bool ok;
    QString newName = QInputDialog::getText(this, "Renommer Preset",
                                            "Nouveau nom pour ce preset :", QLineEdit::Normal,
                                            m_Presets[m_IdSelected].m_Name, &ok);
    if (ok && !newName.isEmpty()) {
        m_Presets[m_IdSelected].m_Name = newName;
        updateUI();
    }
}


// ==========================================================
// RAFRAÎCHISSEMENT VISUEL
// ==========================================================

void PresetWidget::updateUI()
{
    for (int i = 0; i < MAX_PRESETS; ++i) {
        if (i < m_ActiveCount) {
            m_PresetButtons[i]->setText(m_Presets[i].m_Name);
            m_PresetButtons[i]->setVisible(true);

            // Gestion des couleurs avec les feuilles de style (CSS pour Qt)
            if (i == m_IdSelected) {
                // Style SÉLECTIONNÉ
                m_PresetButtons[i]->setStyleSheet(
                    "QPushButton {"
                    "   background-color: #2980b9; " // Bleu actif
                    "   color: white; "
                    "   font-weight: bold; "
                    "   border: none; "
                    "   padding: 5px 10px;"
                    "}"
                    );
            } else {
                // Style INACTIF (avec effet de survol)
                m_PresetButtons[i]->setStyleSheet(
                    "QPushButton {"
                    "   background-color: #ecf0f1; " // Gris clair
                    "   color: #2c3e50; "
                    "   border: 1px solid #bdc3c7; "
                    "   padding: 5px 10px;"
                    "}"
                    "QPushButton:hover {"
                    "   background-color: #dcdde1;" // S'assombrit au survol
                    "}"
                    );
            }
        } else {
            // On cache les boutons qui dépassent le nombre de presets actifs
            m_PresetButtons[i]->setVisible(false);
        }
    }

    // Le bouton "+" disparaît si on a atteint la limite
    m_ButtonPlus->setVisible(m_ActiveCount < MAX_PRESETS);
}

void PresetWidget::clearAllPresets()
{
    m_ActiveCount = 0;
    m_IdSelected = -1;

    // On recrée juste un preset par défaut
    addPreset();
}

QJsonArray PresetWidget::savePresetsToJson() const
{
    QJsonArray presetsArray;

    for (int i = 0; i < m_ActiveCount; ++i) {
        QJsonObject presetObj;
        presetObj["id"] = m_Presets[i].m_PresetId;
        presetObj["name"] = m_Presets[i].m_Name;

        QJsonArray mappingArray;
        for (int t = 0; t < 6; ++t) {
            QJsonArray notesTouche;
            for (const NoteAssignee& note : m_Presets[i].m_MappingTouches[t]) {
                QJsonObject noteObj;
                noteObj["nom"] = note.nom;
                noteObj["frequence"] = note.frequence;
                notesTouche.append(noteObj);
            }
            mappingArray.append(notesTouche);
        }
        presetObj["mapping"] = mappingArray;
        presetsArray.append(presetObj);
    }

    return presetsArray;
}

void PresetWidget::loadPresetsFromJson(const QJsonArray& array)
{
    m_ActiveCount = 0;

    for (int i = 0; i < array.size() && i < MAX_PRESETS; ++i) {
        QJsonObject presetObj = array[i].toObject();

        m_Presets[i].m_PresetId = presetObj["id"].toInt();
        m_Presets[i].m_Name = presetObj["name"].toString();

        // On prépare les 6 listes vides
        m_Presets[i].m_MappingTouches.clear();
        for(int t=0; t<6; t++) {
            m_Presets[i].m_MappingTouches.append(QList<NoteAssignee>());
        }

        if (presetObj.contains("mapping")) {
            QJsonArray mappingArray = presetObj["mapping"].toArray();
            for (int t = 0; t < mappingArray.size() && t < 6; ++t) {
                QJsonArray notesTouche = mappingArray[t].toArray();
                for (int n = 0; n < notesTouche.size(); ++n) {
                    QJsonObject noteObj = notesTouche[n].toObject();
                    NoteAssignee note;
                    note.nom = noteObj["nom"].toString();
                    note.frequence = noteObj["frequence"].toDouble();
                    m_Presets[i].m_MappingTouches[t].append(note);
                }
            }
        }
        m_ActiveCount++;
    }

    if (m_ActiveCount > 0) {
        m_IdSelected = 0;
        emit presetSelected(0);
    }

    updateUI();
}

QStringList PresetWidget::getListeNomsPresets() const
{
    QStringList liste;
    for (int i = 0; i < m_ActiveCount; ++i) {
        liste.append(m_Presets[i].m_Name);
    }
    return liste;
}
