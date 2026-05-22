#include "InstrumentLibrary.h"
#include "SoundEngineManager.h"
#include <QMessageBox> // Pour le placeholder de la fenêtre d'édition
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMessageBox>
#include <QUuid> // Pour générer un identifiant unique lors de l'import
#include "instrumenteditor.h"


InstrumentLibrary::InstrumentLibrary(SoundEngineManager* manager, QWidget *parent)
    : QDialog(parent), m_manager(manager)
{
    setWindowTitle("Bibliothèque d'instruments");
    resize(550, 400);

    // --- Layouts ---
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    QVBoxLayout *btnLayout = new QVBoxLayout();
    btnLayout->setSpacing(10); // Retour de l'espacement aéré entre les boutons

    m_btnAjouter = new QPushButton("Ajouter", this);
    m_btnSelect = new QPushButton("Sélectionner", this);
    m_btnSupprimer = new QPushButton("Supprimer", this);
    m_btnReset = new QPushButton("Réinitialiser (Défaut)", this);
    m_btnEdit = new QPushButton("Éditer", this);
    m_btnSave = new QPushButton("Save", this);
    m_btnOpen = new QPushButton("Open", this);

    // --- LE RETOUR DU STYLE ---
    m_btnSelect->setStyleSheet(
        "background-color: #27ae60; "
        "color: white; "
        "font-weight: bold; "
        "padding: 6px;"
        "border-radius: 3px;"
        );

    // Un petit style rouge pour le bouton supprimer pour éviter les erreurs
    m_btnSupprimer->setStyleSheet(
        "color: #c0392b;"
        );

    btnLayout->addWidget(m_btnAjouter);
    btnLayout->addWidget(m_btnSelect);
    btnLayout->addWidget(m_btnSupprimer);
    btnLayout->addWidget(m_btnReset);
    btnLayout->addWidget(m_btnEdit);
    btnLayout->addStretch();
    btnLayout->addWidget(m_btnSave);
    btnLayout->addWidget(m_btnOpen);

    m_listWidget = new QListWidget(this);
    // Retour de la liste avec une ligne sur deux grisée
    m_listWidget->setAlternatingRowColors(true);

    mainLayout->addLayout(btnLayout);
    mainLayout->addWidget(m_listWidget, 1);

    // --- Connexions de base ---
    connect(m_btnSelect, &QPushButton::clicked, this, &InstrumentLibrary::validerSelection);
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, &InstrumentLibrary::validerSelection);

    // --- CONNEXIONS ---
    connect(m_listWidget, &QListWidget::itemSelectionChanged, this, &InstrumentLibrary::onSelectionChanged);
    connect(m_btnAjouter, &QPushButton::clicked, this, &InstrumentLibrary::onBtnAjouter);
    connect(m_btnSupprimer, &QPushButton::clicked, this, &InstrumentLibrary::onBtnSupprimer);
    connect(m_btnReset, &QPushButton::clicked, this, &InstrumentLibrary::onBtnReset);
    connect(m_btnEdit, &QPushButton::clicked, this, &InstrumentLibrary::onBtnEdit);
    connect(m_btnSave, &QPushButton::clicked, this, &InstrumentLibrary::onBtnSave);
    connect(m_btnOpen, &QPushButton::clicked, this, &InstrumentLibrary::onBtnOpen);

    // Remplissage initial
    rafraichirListe();
}

void InstrumentLibrary::rafraichirListe() {
    // 1. ON COUPE LE MICRO : La liste ne déclenchera plus de onSelectionChanged
    m_listWidget->blockSignals(true);

    // 2. On nettoie et on repeuple en toute sécurité
    m_listWidget->clear();
    QList<Instrument> liste = m_manager->getTousLesInstruments();

    for (int i = 0; i < liste.size(); ++i) {
        QListWidgetItem *item = new QListWidgetItem(liste[i].I_nom);
        item->setData(Qt::UserRole, i);

        if (liste[i].I_isDefault) {
            QFont f = item->font();
            f.setBold(true);
            item->setFont(f);
        }

        m_listWidget->addItem(item);
    }

    // 3. ON RALLUME LE MICRO
    m_listWidget->blockSignals(false);

    // 4. On met à jour l'état des boutons manuellement
    onSelectionChanged();
}

void InstrumentLibrary::onSelectionChanged() {
    QListWidgetItem *item = m_listWidget->currentItem();
    if (!item) {
        m_btnSupprimer->setEnabled(false);
        m_btnReset->setEnabled(false);
        return;
    }

    int index = item->data(Qt::UserRole).toInt();
    Instrument inst = m_manager->getTousLesInstruments().at(index);

    // LA LOGIQUE DE BLOCAGE
    if (inst.I_isDefault) {
        m_btnSupprimer->setEnabled(false); // On ne supprime pas une onde de base
        m_btnReset->setEnabled(true);      // Mais on peut la réinitialiser
    } else {
        m_btnSupprimer->setEnabled(true);  // On peut supprimer un son custom
        m_btnReset->setEnabled(false);     // Un son custom n'a pas d'état "d'usine"
    }
}

void InstrumentLibrary::onBtnAjouter() {
    m_manager->ajouterNouvelInstrument();
    rafraichirListe();
    // Sélectionne automatiquement le dernier créé
    m_listWidget->setCurrentRow(m_listWidget->count() - 1);
}

void InstrumentLibrary::onBtnSupprimer() {
    QListWidgetItem *item = m_listWidget->currentItem();

    // Sécurité vitale : s'il n'y a pas d'item sélectionné, on annule tout !
    if (!item) return;

    int index = item->data(Qt::UserRole).toInt();

    // On supprime
    m_manager->supprimerInstrument(index);

    // On met à jour la vue (Interface)
    rafraichirListe();
}

void InstrumentLibrary::onBtnReset() {
    int index = m_listWidget->currentItem()->data(Qt::UserRole).toInt();
    m_manager->resetInstrumentDefaut(index);
    rafraichirListe(); // Optionnel, mais bien si jamais on affiche des infos modifiées dans la liste
}

void InstrumentLibrary::onBtnEdit() {
    // 1. On récupère la ligne sélectionnée dans l'interface
    QListWidgetItem *item = m_listWidget->currentItem();
    if (!item) return; // Sécurité vitale si on clique dans le vide

    // 2. On récupère l'index et l'instrument correspondant
    int index = item->data(Qt::UserRole).toInt();
    Instrument instrumentAEditer = m_manager->getTousLesInstruments().at(index);

    // 3. On ouvre l'éditeur avec cet instrument
    InstrumentEditor editor(instrumentAEditer, this);

    // 4. On connecte le signal d'application
    connect(&editor, &InstrumentEditor::instrumentApplique, this, [=](Instrument instrumentModifie) {

        // On envoie l'instrument modifié à la bonne place dans le Manager
        m_manager->modifierInstrument(index, instrumentModifie);

        // On rafraîchit la liste au cas où l'utilisateur aurait changé le nom de l'instrument !
        rafraichirListe();

        // On remet la surbrillance bleue au bon endroit
        setInstrumentActif(m_manager->getIndexInstrumentActuel());
    });

    // 5. On affiche la fenêtre
    editor.exec();
}

void InstrumentLibrary::onBtnSave()
{
    // 1. On vérifie qu'un instrument est bien sélectionné dans la liste
    int ligneSelect = m_listWidget->currentRow();
    if (ligneSelect < 0) return;

    // 2. On récupère l'instrument depuis le manager
    QList<Instrument> tousLesInst = m_manager->getTousLesInstruments();
    if (ligneSelect >= tousLesInst.size()) return;
    Instrument inst = tousLesInst[ligneSelect];

    if (inst.I_isDefault == true)
    {
        return;
    }

    // 3. On demande à l'utilisateur OÙ il veut sauvegarder
    QString cheminFichier = QFileDialog::getSaveFileName(
        this,
        "Exporter l'instrument",
        inst.I_nom + ".PolyInst", // Nom par défaut
        "Fichiers d'instruments PolyOrgue (*.PolyInst)"
        );

    if (cheminFichier.isEmpty()) return; // Si l'utilisateur a cliqué sur Annuler

    //On transforme l'instrument en objet JSON (exactement comme dans ton projet)
    QJsonObject instObj;
    instObj["iD"] = inst.I_iD;
    instObj["nom"] = inst.I_nom;
    instObj["waveform"] = static_cast<int>(inst.I_waveform);

    QJsonArray harmArr;
    for (int i = 0; i < 8; ++i) {
        harmArr.append(inst.I_harmonicVolumes[i]);
    }
    instObj["harmonicVolumes"] = harmArr;

    instObj["attackTimeMs"] = inst.I_attackTimeMs;
    instObj["releaseTimeMs"] = inst.I_releaseTimeMs;
    instObj["sustainInfinite"] = inst.I_sustainInfinite;
    instObj["sustainTimeMs"] = inst.I_sustainTimeMs;
    instObj["enableDetuning"] = inst.I_enableDetuning;
    instObj["formatBits"] = inst.I_formatBits;
    instObj["isDefault"] = inst.I_isDefault;

    // 5. On écrit le fichier
    QJsonDocument doc(instObj);
    QFile file(cheminFichier);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(doc.toJson());
        file.close();
        QMessageBox::information(this, "Succès", "Instrument exporté avec succès");
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible de sauvegarder l'instrument.");
    }
}

void InstrumentLibrary::onBtnOpen()
{
    // 1. On demande à l'utilisateur QUEL fichier ouvrir
    QString cheminFichier = QFileDialog::getOpenFileName(
        this,
        "Importer un instrument",
        "",
        "Fichiers d'instruments PolyOrgue (*.PolyInst)"
        );

    if (cheminFichier.isEmpty()) return; // Clic sur Annuler

    // 2. On lit le fichier
    QFile file(cheminFichier);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible de lire le fichier.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        QMessageBox::critical(this, "Erreur", "Fichier corrompu ou format invalide.");
        return;
    }

    // 3. On extrait les données
    QJsonObject instObj = doc.object();
    Instrument nouvelInst;

    // 4. On génère un NOUVEL identifiant pour éviter les conflits avec le projet
    nouvelInst.I_iD = QUuid::createUuid().toString();
    nouvelInst.I_nom = instObj["nom"].toString();
    nouvelInst.I_waveform = static_cast<WaveType>(instObj["waveform"].toInt());

    QJsonArray harmArray = instObj["harmonicVolumes"].toArray();
    for (int i = 0; i < 8; ++i) {
        if (i < harmArray.size()) {
            nouvelInst.I_harmonicVolumes[i] = static_cast<float>(harmArray[i].toDouble());
        } else {
            nouvelInst.I_harmonicVolumes[i] = (i == 0) ? 1.0f : 0.0f; // Sécurité si le tableau est trop petit
        }
    }

    nouvelInst.I_attackTimeMs = instObj["attackTimeMs"].toDouble(10.0);
    nouvelInst.I_releaseTimeMs = instObj["releaseTimeMs"].toDouble(300.0);
    nouvelInst.I_sustainInfinite = instObj["sustainInfinite"].toBool(true);
    nouvelInst.I_sustainTimeMs = instObj["sustainTimeMs"].toDouble(0.0);
    nouvelInst.I_enableDetuning = instObj["enableDetuning"].toBool(false);
    nouvelInst.I_formatBits = instObj["formatBits"].toInt(16);

    //On force isDefault à false car c'est un instrument rajouté manuellement
    nouvelInst.I_isDefault = false;

    // 5. On l'ajoute au moteur audio
    m_manager->chargerInstrumentProjet(nouvelInst);

    // 6. On rafraîchit la liste visuelle pour voir le nouvel instrument
    rafraichirListe();

    // On sélectionne le dernier de la liste (celui qu'on vient d'ajouter)
    m_listWidget->setCurrentRow(m_listWidget->count() - 1);

    QMessageBox::information(this, "Succès", "L'instrument " + nouvelInst.I_nom + " a été importé");
}

void InstrumentLibrary::validerSelection() {
    QListWidgetItem *item = m_listWidget->currentItem();

    if (item) {
        // On récupère l'index du tableau (la donnée cachée) que l'utilisateur a choisi
        int index = item->data(Qt::UserRole).toInt();

        // On émet le signal pour prévenir le Manager
        emit instrumentSelected(index);

        // On ferme la fenêtre proprement
        accept();
    }
}

void InstrumentLibrary::setInstrumentActif(int indexActuel) {
    // On parcourt tous les éléments de la liste un par un
    for (int i = 0; i < m_listWidget->count(); ++i) {
        QListWidgetItem *item = m_listWidget->item(i);

        // Si la donnée cachée correspond à l'index de l'instrument actuel
        if (item->data(Qt::UserRole).toInt() == indexActuel) {

            // On le sélectionne (ce qui affichera la barre bleue de sélection)
            m_listWidget->setCurrentItem(item);

            break; // On a trouvé, on peut arrêter de chercher
        }
    }
}
