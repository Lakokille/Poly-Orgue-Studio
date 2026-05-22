#include "mappingwidget.h"
#include <QDebug>
#include "noteselectiondialog.h"

MappingWidget::MappingWidget(QWidget *parent) : QWidget(parent)
{
    m_mainLayout = new QVBoxLayout(this);
    m_mainLayout->setContentsMargins(0, 0, 0, 0);

    //Titre
    QLabel *titre = new QLabel("<h2>Configuration du Mapping</h2>", this);
    titre->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(titre);

    // Elle explique les deux actions principales : l'édition et la suppression
    QLabel *astuceMapping = new QLabel("<b>Astuce :</b> Cliquez sur '...' pour modifier la touche | Cliquez sur une note pour la supprimer.", this);
    astuceMapping->setStyleSheet("color: gray; font-size: 11px;");
    astuceMapping->setAlignment(Qt::AlignCenter);
    m_mainLayout->addWidget(astuceMapping);

    // On prépare nos listes vides pour la mémoire
    for(int i=0; i<6; ++i) {
        m_uiMappings.append(QList<NoteAssignee>());
    }

    // Boucle pour créer les 6 lignes
    // Boucle pour créer les 6 lignes
    for(int i = 0; i < 6; ++i) {
        QHBoxLayout *rowLayout = new QHBoxLayout();

        // 1. Le nom de la touche (Inchangé)
        QLabel *noteLabel = new QLabel(QString("Touche %1 : ").arg(i + 1), this);
        noteLabel->setFixedWidth(80);

        // 2. Le conteneur des notes (Inchangé)
        QHBoxLayout *tagsLayout = new QHBoxLayout();
        tagsLayout->setSpacing(5);
        tagsLayout->setAlignment(Qt::AlignLeft);
        m_tagsLayouts.append(tagsLayout);

        // 3. LE BOUTON MODIFIÉ : On remplace "+" par "..." ou "Éditer"
        QPushButton *editBtn = new QPushButton("...", this);
        editBtn->setFixedWidth(40);
        editBtn->setToolTip("Éditer les notes");

        // CONNEXION À LA NOUVELLE FENÊTRE
        connect(editBtn, &QPushButton::clicked, this, [=]() {
            // On ouvre la fenêtre avec les notes actuelles de la touche i
            NoteSelectionDialog dialog(m_uiMappings[i], this);

            if (dialog.exec() == QDialog::Accepted) {
                m_uiMappings[i] = dialog.getNotesChoisies();

                // --- Sécurité Liste Vide ---
                QList<NoteAssignee> notesAEnvoyer = m_uiMappings[i];
                if (notesAEnvoyer.isEmpty()) {
                    notesAEnvoyer.append({"Vide", 0.0f}); // Fausse note silencieuse
                }

                emit mappingUpdated(i, notesAEnvoyer); // On envoie la liste sécurisée
                emit mappingChanged();
                actualiserAffichageLigne(i);
            }
        });

        // On assemble la ligne
        rowLayout->addWidget(noteLabel);
        rowLayout->addLayout(tagsLayout);
        rowLayout->addStretch();
        rowLayout->addWidget(editBtn);

        m_mainLayout->addLayout(rowLayout);
    }

    //Notes par Défault
    ajouterNoteUI(0, "Do 4", 261.63f);
    ajouterNoteUI(1, "Ré 4", 293.66f);
    ajouterNoteUI(2, "Mi 4", 329.63f);
    ajouterNoteUI(3, "Fa 4", 349.23f);
    ajouterNoteUI(4, "Sol 4", 392.00f);
    ajouterNoteUI(5, "La 4", 440.00f);

    m_mainLayout->addStretch();
}

void MappingWidget::ajouterNoteUI(int indexTouche, QString nomNote, float frequence) {
    if (m_uiMappings[indexTouche].size() >= 6) {
        qDebug() << "Limite de notes atteinte pour la touche" << indexTouche;
        return;
    }

    NoteAssignee nouvelleNote;
    nouvelleNote.nom = nomNote;
    nouvelleNote.frequence = frequence;

    // Mise à jour de la mémoire interne (qui stocke maintenant des objets NoteAssignee)
    m_uiMappings[indexTouche].append(nouvelleNote);

    // On envoie la nouvelle liste au Manager
    emit mappingUpdated(indexTouche, m_uiMappings[indexTouche]);

    // --- Création de l'interface graphique (la "bulle" de la note) ---
    QPushButton *tagBtn = new QPushButton(nomNote, this);
    tagBtn->setCursor(Qt::PointingHandCursor); // Affiche la petite main au survol

    tagBtn->setStyleSheet(
        "QPushButton {"
        "   background-color: #2980b9;"
        "   color: white;"
        "   border-radius: 5px;"
        "   padding: 4px 8px;"
        "   font-weight: bold;"
        "   border: none;"
        "}"
        "QPushButton:hover {"
        "   background-color: #C0392B;" // Devient rouge
        "   text-decoration: line-through;" // Barre le texte
        "}"
        );
    tagBtn->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    // On l'ajoute au layout
    m_tagsLayouts[indexTouche]->addWidget(tagBtn);

    // --- MODIFIÉ : On passe l'objet 'nouvelleNote' entier à la fonction de suppression ---
    connect(tagBtn, &QPushButton::clicked, [=]()
            {
                supprimerNoteUI(indexTouche, nouvelleNote, tagBtn);
            });

    emit mappingChanged();
}

void MappingWidget::supprimerNoteUI(int indexTouche, NoteAssignee note, QPushButton* boutonVisuel) {

    m_uiMappings[indexTouche].removeOne(note);

    // --- Sécurité Liste Vide ---
    QList<NoteAssignee> notesAEnvoyer = m_uiMappings[indexTouche];
    if (notesAEnvoyer.isEmpty()) {
        notesAEnvoyer.append({"Vide", 0.0f});
    }

    emit mappingUpdated(indexTouche, notesAEnvoyer); // Envoi sécurisé

    boutonVisuel->deleteLater();
    qDebug() << "Note" << note.nom << "supprimée de la touche" << indexTouche;
    emit mappingChanged();
}

void MappingWidget::actualiserAffichageLigne(int indexTouche) {
    // 1. On vide le layout visuel des anciennes bulles
    QLayoutItem *child;
    while ((child = m_tagsLayouts[indexTouche]->takeAt(0)) != nullptr) {
        if (child->widget()) child->widget()->deleteLater();
        delete child;
    }

    // 2. On recrée les bulles avec la nouvelle structure NoteAssignee
    QList<NoteAssignee> temp = m_uiMappings[indexTouche];
    m_uiMappings[indexTouche].clear();

    for (const NoteAssignee& note : temp) {
        ajouterNoteUI(indexTouche, note.nom, note.frequence);
    }
}

void MappingWidget::chargerMappingComplet(const QList<QList<NoteAssignee>>& nouveauMapping) {
    // 1. On met à jour la mémoire interne
    m_uiMappings = nouveauMapping;

    // 2. On boucle sur les 6 touches pour mettre à jour l'interface ET l'audio
    for(int i = 0; i < 6; ++i) {

        // Mise à jour visuelle (les bulles bleues)
        actualiserAffichageLigne(i);

        // --- SÉCURITÉ AUDIO : On prévient le moteur pour chaque touche ---
        QList<NoteAssignee> notesAEnvoyer = m_uiMappings[i];

        if (notesAEnvoyer.isEmpty()) {
            // Si la touche du preset est vide, on force le 0 Hz pour couper le son
            notesAEnvoyer.append({"Vide", 0.0f});
        }

        // On envoie le signal au SoundEngineManager
        emit mappingUpdated(i, notesAEnvoyer);
    }

    // On prévient le système que le mapping a changé (pour les sauvegardes auto)
    emit mappingChanged();
}

void MappingWidget::assignNotesToKey(int keyId, const QList<NoteAssignee>& notes) {
    if (keyId < 0 || keyId >= 6) return;

    qDebug() << "1. Le MappingWidget a bien reçu l'accord pour la touche :" << keyId;

    // 1. On remplace totalement la mémoire de cette touche par les notes de l'accord
    m_uiMappings[keyId] = notes;

    // 2. On FORCE l'interface à effacer les anciennes bulles et à dessiner les nouvelles
    actualiserAffichageLigne(keyId);

    emit mappingChanged();

    // --- Sécurité Liste Vide ---
    QList<NoteAssignee> notesAEnvoyer = m_uiMappings[keyId];
    if (notesAEnvoyer.isEmpty()) {
        notesAEnvoyer.append({"Vide", 0.0f});
    }

    // 4. On prévient le moteur audio avec la liste sécurisée
    emit mappingUpdated(keyId, notesAEnvoyer);

    qDebug() << "2. Affichage actualisé avec" << notes.size() << "notes !";
}

void MappingWidget::sauvegarderMappingFichier() {
    // 1. On demande à l'utilisateur où sauvegarder et on impose NOTRE extension (.synth)
    QString fileName = QFileDialog::getSaveFileName(this,
                                                    "Sauvegarder le Mapping",
                                                    "",
                                                    "Fichier Preset Synthé (*.synth)");

    // Si l'utilisateur annule, on arrête tout
    if (fileName.isEmpty()) return;

    // 2. On prépare le document texte (au format JSON)
    QJsonArray tableauPrincipal; // Contiendra nos 6 touches

    for (int i = 0; i < 6; ++i) {
        QJsonArray notesTouche; // Contiendra les notes de cette touche

        for (const NoteAssignee& note : m_uiMappings[i]) {
            QJsonObject objetNote;
            objetNote["nom"] = note.nom;
            objetNote["frequence"] = note.frequence;

            notesTouche.append(objetNote);
        }
        tableauPrincipal.append(notesTouche);
    }

    QJsonDocument document(tableauPrincipal);

    // 3. On écrit tout ça dans le fichier texte !
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(document.toJson());
        file.close();
        qDebug() << "Fichier sauvegardé avec succès :" << fileName;
    } else {
        qDebug() << "Erreur : Impossible d'écrire le fichier.";
    }
}

void MappingWidget::ouvrirMappingFichier() {
    // 1. On demande à l'utilisateur de choisir un fichier avec NOTRE extension
    QString fileName = QFileDialog::getOpenFileName(this,
                                                    "Ouvrir un Mapping",
                                                    "",
                                                    "Fichier Preset Synthé (*.synth)");

    if (fileName.isEmpty()) return;

    // 2. On ouvre et on lit tout le texte du fichier
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qDebug() << "Erreur : Impossible de lire le fichier.";
        return;
    }

    QByteArray donneesFichier = file.readAll();
    file.close();

    // 3. On traduit le texte en "Tableau Qt" (Désérialisation JSON)
    QJsonDocument document = QJsonDocument::fromJson(donneesFichier);
    if (!document.isArray()) {
        qDebug() << "Erreur : Le fichier est corrompu ou invalide.";
        return;
    }

    QJsonArray tableauPrincipal = document.array();
    QList<QList<NoteAssignee>> nouveauMapping;

    // 4. On reconstruit nos objets C++
    for (int i = 0; i < tableauPrincipal.size(); ++i) {
        QList<NoteAssignee> listeNotes;
        QJsonArray notesTouche = tableauPrincipal[i].toArray();

        for (int j = 0; j < notesTouche.size(); ++j) {
            QJsonObject objetNote = notesTouche[j].toObject();

            NoteAssignee note;
            note.nom = objetNote["nom"].toString();
            note.frequence = objetNote["frequence"].toDouble();

            listeNotes.append(note);
        }
        nouveauMapping.append(listeNotes);
    }

    chargerMappingComplet(nouveauMapping);

    qDebug() << "Fichier chargé avec succès !";
}

