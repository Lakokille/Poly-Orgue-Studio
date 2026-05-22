#include "MusicWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <editmusicwidget.h>

MusicWidget::MusicWidget(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    this->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Expanding);

    // --- 1. TITRE ---
    QLabel *titleLabel = new QLabel("<h2>Gestionnaire de Musiques</h2>", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // --- ASTUCE VISUELLE ---
    QLabel *labelDescription = new QLabel("<b>Astuce :</b> Clic gauche = Sélectionner | Clic droit = Menu contextuel", this);
    labelDescription->setStyleSheet("color: gray; font-size: 11px;");
    labelDescription->setAlignment(Qt::AlignLeft);
    mainLayout->addWidget(labelDescription);

    // --- 2. BOUTONS SUPÉRIEURS (Nettoyés !) ---
    QHBoxLayout *topLayout = new QHBoxLayout();
    m_btnNew = new QPushButton("📄 Nouvelle", this);
    m_btnOpen = new QPushButton("📂 Ouvrir", this);
    m_btnSave = new QPushButton("💾 Sauvegarder", this);
    m_btnLibrary = new QPushButton("📚 Bibliothèque", this);

    topLayout->addWidget(m_btnNew);
    topLayout->addWidget(m_btnOpen);
    topLayout->addWidget(m_btnSave);
    topLayout->addWidget(m_btnLibrary);

    mainLayout->addLayout(topLayout);

    // --- 3. LE TABLEAU DES MUSIQUES ---
    m_musicTable = new QTableWidget(0, 3, this); // 0 lignes, 3 colonnes
    m_musicTable->setHorizontalHeaderLabels({"Nom", "Description", "Notes Tombantes"});

    m_musicTable->setMinimumSize(0, 0);
    m_musicTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // 1. On donne les comportements spécifiques à chaque colonne :
    // La colonne 0 (Nom) est modifiable à la main
    m_musicTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Interactive);

    // La colonne 1 (Description) va s'étirer automatiquement pour combler tout le vide !
    m_musicTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    // La colonne 2 (Notes Tombantes) est modifiable à la main
    m_musicTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Interactive);

    m_musicTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_musicTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // 2. On donne une belle taille de départ aux colonnes 0 et 2
    m_musicTable->setColumnWidth(0, 100); // 200 pixels de large pour bien voir le nom
    m_musicTable->resizeColumnToContents(2);

    // 3. IMPORTANT : On désactive l'étirement forcé de la dernière colonne !
    m_musicTable->horizontalHeader()->setStretchLastSection(false);

    mainLayout->addWidget(m_musicTable);

    // --- 4. BOUTONS INFÉRIEURS (Actions de lecture) ---
    QHBoxLayout *bottomButtonsLayout = new QHBoxLayout();
    m_btnListen = new QPushButton("🎧 Écouter", this);
    m_btnAdd = new QPushButton("+ Ajouter à la session", this);

    // Style pour le bouton d'ajout
    m_btnAdd->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; padding: 5px;");

    bottomButtonsLayout->addStretch();
    bottomButtonsLayout->addWidget(m_btnListen);
    bottomButtonsLayout->addWidget(m_btnAdd);
    mainLayout->addLayout(bottomButtonsLayout);

    // --- 5. CONNEXIONS ---
    connect(m_btnAdd, &QPushButton::clicked, this, &MusicWidget::onAddButtonClicked);
    connect(m_btnNew, &QPushButton::clicked, this, &MusicWidget::onNewButtonClicked);
    connect(m_btnOpen, &QPushButton::clicked, this, &MusicWidget::onOpenButtonClicked);
    connect(m_btnSave, &QPushButton::clicked, this, &MusicWidget::onSaveButtonClicked);
    connect(m_btnLibrary, &QPushButton::clicked, this, &MusicWidget::onLibraryButtonClicked);
    connect(m_btnListen, &QPushButton::clicked, this, &MusicWidget::onListenButtonClicked);

    m_musicTable->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_musicTable, &QTableWidget::customContextMenuRequested, this, &MusicWidget::showContextMenu);
}

void MusicWidget::onAddButtonClicked()
{
    // 1. On vérifie d'abord si une ligne est bien sélectionnée
    int ligneSelectionnee = m_musicTable->currentRow();

    if (ligneSelectionnee < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez d'abord sélectionner une musique à charger");
        return;
    }

    // 2. Fenêtre bloquante de confirmation
    QMessageBox::StandardButton reply;
    reply = QMessageBox::warning(this, "Chargement de la musique",
                                 "Tous les paramètres de la musique vont être chargés.\n"
                                 "Êtes-vous sûr de vouloir effectuer cette action ?",
                                 QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // 3. On récupère la VRAIE musique depuis notre mémoire (playlist)
        MusicTrack trackActuelle = m_playlist[ligneSelectionnee];

        // 4. On l'envoie au moteur principal !
        emit loadMusicRequested(trackActuelle);
    }
}

// ==========================================
// GESTION DES FICHIERS .PolyMus
// ==========================================

void MusicWidget::onNewButtonClicked()
{
    // 1. On crée une nouvelle piste en mémoire
    MusicTrack nouvellePiste;
    nouvellePiste.nom = "Nouvelle Musique";
    nouvellePiste.description = "Description...";
    nouvellePiste.hasFallingNotes = false;

    // On l'ajoute à notre playlist interne
    m_playlist.append(nouvellePiste);

    // 2. On met à jour l'interface graphique (le tableau) !
    int newRow = m_musicTable->rowCount(); // On trouve l'index pour la nouvelle ligne (à la fin)
    m_musicTable->insertRow(newRow);       // On insère une vraie ligne vide

    // On remplit les 3 colonnes de cette nouvelle ligne
    m_musicTable->setItem(newRow, 0, new QTableWidgetItem(nouvellePiste.nom));
    m_musicTable->setItem(newRow, 1, new QTableWidgetItem(nouvellePiste.description));

    QTableWidgetItem *checkItem = new QTableWidgetItem("❌"); // Pas de notes tombantes par défaut
    checkItem->setTextAlignment(Qt::AlignCenter);
    m_musicTable->setItem(newRow, 2, checkItem);

    // On sélectionne automatiquement cette nouvelle ligne pour l'utilisateur
    m_musicTable->selectRow(newRow);

    QMessageBox::information(this, "Nouvelle Musique",
                             "Une nouvelle musique a été ajoutée à la liste.\nN'oubliez pas de la sauvegarder");
}

void MusicWidget::onSaveButtonClicked()
{
    // 1. On vérifie quelle musique est sélectionnée dans le tableau
    int ligneSelectionnee = m_musicTable->currentRow();

    if (ligneSelectionnee < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner une musique à sauvegarder !");
        return;
    }

    // 2. IMPORTANT : On utilise une référence (&) pour modifier la vraie piste dans la liste
    MusicTrack &trackAsauvegarder = m_playlist[ligneSelectionnee];

    // On détermine le chemin de départ
    QString defaultPath = trackAsauvegarder.filePath;

    // On ouvre TOUJOURS la fenêtre de dialogue
    QString filePath = QFileDialog::getSaveFileName(this,
                                                    "Sauvegarder la Musique",
                                                    defaultPath,
                                                    "Fichier PolyMus (*.PolyMus)");

    if (filePath.isEmpty()) return; // L'utilisateur a annulé

    // On met à jour le chemin en mémoire dans la playlist !
    trackAsauvegarder.filePath = filePath;

    // 3. On fabrique l'objet JSON qui contient tout
    QJsonObject musicObj;
    musicObj["nom"] = trackAsauvegarder.nom;
    musicObj["description"] = trackAsauvegarder.description;
    musicObj["hasFallingNotes"] = trackAsauvegarder.hasFallingNotes;

    musicObj["leftPanel"] = trackAsauvegarder.leftPanelSettings;
    musicObj["instrument"] = trackAsauvegarder.instrumentSettings;
    musicObj["mapping"] = trackAsauvegarder.mappingSettings;
    musicObj["partition"] = trackAsauvegarder.partitionData;

    // 4. On écrit le fichier
    QJsonDocument doc(musicObj);
    QFile file(filePath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(doc.toJson());
        file.close();

        QMessageBox::information(this, "Succès", "La musique a été sauvegardée");
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible de sauvegarder le fichier .PolyMus");
    }
}

void MusicWidget::onOpenButtonClicked()
{
    QString filePath = QFileDialog::getOpenFileName(this,
                                                    "Ouvrir une Musique",
                                                    "",
                                                    "Fichier PolyMus (*.PolyMus)");
    if (filePath.isEmpty()) return;

    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible de lire le fichier.");
        return;
    }

    QByteArray fileData = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(fileData);
    if (!doc.isObject()) {
        QMessageBox::warning(this, "Erreur", "Le fichier .PolyMus est corrompu ou n'est pas valide.");
        return;
    }

    QJsonObject musicObj = doc.object();

    MusicTrack nouvellePiste;
    nouvellePiste.filePath = filePath;
    nouvellePiste.nom = musicObj["nom"].toString();
    nouvellePiste.description = musicObj["description"].toString();
    nouvellePiste.hasFallingNotes = musicObj["hasFallingNotes"].toBool();
    nouvellePiste.leftPanelSettings = musicObj["leftPanel"].toObject();
    nouvellePiste.instrumentSettings = musicObj["instrument"].toObject();
    nouvellePiste.mappingSettings = musicObj["mapping"].toArray();
    nouvellePiste.partitionData = musicObj["partition"].toArray();

    // On l'ajoute à notre mémoire (la playlist)
    m_playlist.append(nouvellePiste);

    // --- MISE À JOUR DU TABLEAU ---
    // On ne vide plus le tableau ! On regarde combien de lignes il y a, et on ajoute à la fin.
    int row = m_musicTable->rowCount();
    m_musicTable->insertRow(row);

    m_musicTable->setItem(row, 0, new QTableWidgetItem(nouvellePiste.nom));
    m_musicTable->setItem(row, 1, new QTableWidgetItem(nouvellePiste.description));

    QTableWidgetItem *checkItem = new QTableWidgetItem(nouvellePiste.hasFallingNotes ? "✅" : "❌");
    checkItem->setTextAlignment(Qt::AlignCenter);
    m_musicTable->setItem(row, 2, checkItem);

    // On sélectionne la ligne qu'on vient d'ajouter
    m_musicTable->selectRow(row);
}

void MusicWidget::onEditButtonClicked()
{
    int row = m_musicTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner une musique à éditer.");
        return;
    }

    // Au lieu de créer la fenêtre, on émet le signal avec la bonne musique !
    emit editMusicRequested(m_playlist[row]);
}

void MusicWidget::onLibraryButtonClicked()
{
    // 1. On demande à l'utilisateur de choisir le dossier de sa bibliothèque
    QString dirPath = QFileDialog::getExistingDirectory(this,
                                                        "Sélectionner le dossier de la Bibliothèque",
                                                        "", // Chemin de départ (vide = dernier dossier utilisé)
                                                        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (dirPath.isEmpty()) return; // L'utilisateur a annulé

    // 2. On prépare l'outil QDir pour scanner ce dossier
    QDir dir(dirPath);

    // On lui dit de ne regarder que les fichiers .PolyMus
    QStringList filters;
    filters << "*.PolyMus";
    dir.setNameFilters(filters);
    dir.setFilter(QDir::Files | QDir::NoSymLinks);

    // On récupère la liste de tous les fichiers trouvés
    QFileInfoList fileList = dir.entryInfoList();

    if (fileList.isEmpty()) {
        QMessageBox::information(this, "Bibliothèque", "Aucun fichier .PolyMus n'a été trouvé dans ce dossier.");
        return;
    }

    int musiquesAjoutees = 0;

    // 3. On parcourt chaque fichier trouvé pour l'importer
    for (const QFileInfo &fileInfo : fileList) {

        QFile file(fileInfo.absoluteFilePath());
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            continue; // Si on n'arrive pas à l'ouvrir, on passe au suivant sans planter
        }

        QByteArray fileData = file.readAll();
        file.close();

        QJsonDocument doc = QJsonDocument::fromJson(fileData);
        if (!doc.isObject()) {
            continue; // Si le JSON est invalide/corrompu, on l'ignore
        }

        QJsonObject musicObj = doc.object();

        // On fabrique notre objet MusicTrack (comme dans "Ouvrir")
        MusicTrack nouvellePiste;
        nouvellePiste.filePath = fileInfo.absoluteFilePath(); // Le chemin complet du fichier
        nouvellePiste.nom = musicObj["nom"].toString();
        nouvellePiste.description = musicObj["description"].toString();
        nouvellePiste.hasFallingNotes = musicObj["hasFallingNotes"].toBool();
        nouvellePiste.leftPanelSettings = musicObj["leftPanel"].toObject();
        nouvellePiste.instrumentSettings = musicObj["instrument"].toObject();
        nouvellePiste.mappingSettings = musicObj["mapping"].toArray();
        nouvellePiste.partitionData = musicObj["partition"].toArray();

        // On l'ajoute à notre mémoire (la playlist)
        m_playlist.append(nouvellePiste);

        // On l'ajoute visuellement dans le tableau
        int row = m_musicTable->rowCount();
        m_musicTable->insertRow(row);

        m_musicTable->setItem(row, 0, new QTableWidgetItem(nouvellePiste.nom));
        m_musicTable->setItem(row, 1, new QTableWidgetItem(nouvellePiste.description));

        QTableWidgetItem *checkItem = new QTableWidgetItem(nouvellePiste.hasFallingNotes ? "✅" : "❌");
        checkItem->setTextAlignment(Qt::AlignCenter);
        m_musicTable->setItem(row, 2, checkItem);

        musiquesAjoutees++;
    }

    // 4. Petit message de confirmation
    QMessageBox::information(this, "Bibliothèque Chargée",
                             QString("%1 musique(s) ont été importées avec succès").arg(musiquesAjoutees));
}

void MusicWidget::onListenButtonClicked()
{
    // 1. On regarde quelle ligne est cliquée dans le tableau
    int ligneSelectionnee = m_musicTable->currentRow();

    if (ligneSelectionnee < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner une musique dans le tableau");
        return;
    }

    // 2. On récupère la bonne musique dans notre liste
    MusicTrack trackAecouter = m_playlist[ligneSelectionnee];

    // 3. On l'envoie !
    emit listenMusicRequested(trackAecouter);
}

void MusicWidget::onDeleteButtonClicked()
{
    // 1. On vérifie quelle ligne est sélectionnée
    int ligneSelectionnee = m_musicTable->currentRow();

    if (ligneSelectionnee < 0) {
        QMessageBox::warning(this, "Attention", "Veuillez sélectionner une musique à supprimer !");
        return;
    }

    // 2. On demande confirmation
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmation",
                                  "Voulez-vous vraiment retirer cette musique de la liste ?\n(Le fichier original ne sera pas supprimé du disque)",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // 3. On retire la musique de la mémoire (TRÈS IMPORTANT de le faire en premier)
        m_playlist.removeAt(ligneSelectionnee);

        // 4. On retire la ligne visuelle du tableau
        m_musicTable->removeRow(ligneSelectionnee);
    }
}

void MusicWidget::onClearButtonClicked()
{
    // Si la liste est déjà vide, on ne fait rien
    if (m_playlist.isEmpty()) return;

    // On demande une grosse confirmation
    QMessageBox::StandardButton reply;
    reply = QMessageBox::warning(this, "Vider la liste",
                                 "Attention, vous allez retirer TOUTES les musiques de la session.\nÊtes-vous sûr ?",
                                 QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // 1. On vide la mémoire
        m_playlist.clear();

        // 2. On remet le tableau à zéro ligne
        m_musicTable->setRowCount(0);
    }
}

void MusicWidget::showContextMenu(const QPoint &pos)
{
    // On vérifie sur quelle ligne on a cliqué
    int ligneCliquee = m_musicTable->rowAt(pos.y());

    // On crée le menu
    QMenu contextMenu(this);

    // 1. Actions spécifiques à une ligne (ne s'affichent que si on clique sur une vraie musique)
    if (ligneCliquee >= 0) {
        // On force la sélection de la ligne sur laquelle on a fait clic droit
        m_musicTable->selectRow(ligneCliquee);

        QAction *actionEdit = new QAction("✏️ Éditer", this);
        QAction *actionDelete = new QAction("🗑️ Supprimer", this);

        connect(actionEdit, &QAction::triggered, this, &MusicWidget::onEditButtonClicked);
        connect(actionDelete, &QAction::triggered, this, &MusicWidget::onDeleteButtonClicked);

        contextMenu.addAction(actionEdit);
        contextMenu.addAction(actionDelete);
        contextMenu.addSeparator(); // Petite ligne de séparation visuelle
    }

    // 2. Action globale du tableau (toujours disponible)
    QAction *actionClear = new QAction("Tout Vider", this);
    connect(actionClear, &QAction::triggered, this, &MusicWidget::onClearButtonClicked);
    contextMenu.addAction(actionClear);

    // On affiche le menu exactement là où se trouve la souris !
    contextMenu.exec(m_musicTable->viewport()->mapToGlobal(pos));
}

void MusicWidget::viderSession()
{
    m_playlist.clear(); // Vide la liste interne de tes musiques

    // Si tu utilises un tableau (QTableWidget) ou une liste (QListWidget) pour l'affichage :
    m_musicTable->setRowCount(0); // Vide l'affichage visuel !
}

QJsonArray MusicWidget::saveSessionToJson() const
{
    QJsonArray arrayMusiques;

    for (const MusicTrack& track : m_playlist) {
        QJsonObject trackObj;
        trackObj["nom"] = track.nom;
        trackObj["description"] = track.description;
        trackObj["hasFallingNotes"] = track.hasFallingNotes;
        trackObj["instrumentSettings"] = track.instrumentSettings;
        trackObj["mappingSettings"] = track.mappingSettings;
        trackObj["leftPanelSettings"] = track.leftPanelSettings;
        trackObj["partitionData"] = track.partitionData;

        arrayMusiques.append(trackObj);
    }

    return arrayMusiques;
}

void MusicWidget::loadSessionFromJson(const QJsonArray& arrayMusiques)
{
    // On s'assure que la liste est vide avant de charger le projet
    viderSession();

    for (int i = 0; i < arrayMusiques.size(); ++i) {
        QJsonObject trackObj = arrayMusiques[i].toObject();
        MusicTrack track;

        // On récupère toutes les données (y compris hasFallingNotes)
        track.nom = trackObj["nom"].toString();
        track.description = trackObj["description"].toString();
        track.hasFallingNotes = trackObj["hasFallingNotes"].toBool();
        track.instrumentSettings = trackObj["instrumentSettings"].toObject();
        track.mappingSettings = trackObj["mappingSettings"].toArray();
        track.leftPanelSettings = trackObj["leftPanelSettings"].toObject();
        track.partitionData = trackObj["partitionData"].toArray();

        // On l'ajoute à la mémoire
        m_playlist.append(track);

        // --- MISE À JOUR DU TABLEAU (Copie exacte de ton code d'origine) ---
        int row = m_musicTable->rowCount();
        m_musicTable->insertRow(row);

        m_musicTable->setItem(row, 0, new QTableWidgetItem(track.nom));
        m_musicTable->setItem(row, 1, new QTableWidgetItem(track.description));

        QTableWidgetItem *checkItem = new QTableWidgetItem(track.hasFallingNotes ? "✅" : "❌");
        checkItem->setTextAlignment(Qt::AlignCenter);
        m_musicTable->setItem(row, 2, checkItem);
    }
}

void MusicWidget::sauvegarderModification(const MusicTrack& ancienneTrack, const MusicTrack& nouvelleTrack)
{
    // 1. On cherche où était cette musique dans notre playlist
    for (int i = 0; i < m_playlist.size(); ++i) {
        // On la retrouve grâce à son ancien nom
        if (m_playlist[i].nom == ancienneTrack.nom) {

            // 2. On met à jour la mémoire
            m_playlist[i] = nouvelleTrack;

            // 3. On met à jour le tableau visuel (Ligne i)
            m_musicTable->item(i, 0)->setText(nouvelleTrack.nom);
            m_musicTable->item(i, 1)->setText(nouvelleTrack.description);

            QTableWidgetItem *checkItem = m_musicTable->item(i, 2);
            if (checkItem) {
                checkItem->setText(nouvelleTrack.hasFallingNotes ? "✅" : "❌");
            }
            return; // C'est fini, on sort de la fonction !
        }
    }

    // 4. (Optionnel) Si on ne l'a pas trouvée, c'est que c'est une TOUTE NOUVELLE musique
    // Ici tu pourrais appeler ta fonction pour ajouter une nouvelle ligne au tableau.
}
