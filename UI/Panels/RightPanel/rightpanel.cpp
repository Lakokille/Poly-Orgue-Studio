#include "RightPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "keyselectiondialog.h"

//Initialise le panneau latéral droit (Gestion des données)
RightPanel::RightPanel(QWidget *parent) : QWidget(parent) {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    //--INSTANCIATION DES MODULES--//

    //Éditeur de Mapping (Touches <-> Notes)
    m_MappingWidget = new MappingWidget(this);
    mainLayout->addWidget(m_MappingWidget);

    //Gestionnaire de Préréglages
    m_PresetWidget = new PresetWidget(this);
    mainLayout->addWidget(m_PresetWidget);

    //Générateur et Banque d'Accords
    m_ChordBankWidget = new ChordBankWidget(this);
    mainLayout->addWidget(m_ChordBankWidget);

    //Gestionnaire de Bibliothèque Musicale
    // Le paramètre "1" (Stretch Factor) permet à ce widget de prendre tout l'espace vertical restant
    m_MusicWidget = new MusicWidget(this);
    mainLayout->addWidget(m_MusicWidget, 1);

    mainLayout->addStretch();

    //--CONNEXIONS--//
    //Chargement d'un Preset -> Affichage UI
    // Lorsqu'un preset est sélectionné, on injecte ses données dans l'interface visuelle
    connect(m_PresetWidget, &PresetWidget::presetSelected, this, [=](int presetId) {
        QList<QList<NoteAssignee>> data = m_PresetWidget->getMappingData(presetId);
        m_MappingWidget->chargerMappingComplet(data);
    });


    //Modification UI -> Sauvegarde dans le Preset actif ---
    //Toute modification manuelle sur le mapping est automatiquement sauvegardée dans le preset en cours
    connect(m_MappingWidget, &MappingWidget::mappingChanged, this, [=]() {
        QList<QList<NoteAssignee>> mappingActuel = m_MappingWidget->getToutLeMapping();
        m_PresetWidget->onMappingChanged(mappingActuel);
    });


    //Ajout d'un Accord -> Sélection Touche -> Mapping ---
    connect(m_ChordBankWidget, &ChordBankWidget::addChordRequested, this, [=](const QList<NoteAssignee>& notesAccord) {

        //Ouverture d'une boîte de dialogue pour cibler une touche matérielle
        KeySelectionDialog dialog(this);

        //Validation par l'utilisateur
        if (dialog.exec() == QDialog::Accepted) {

            //Récupération de l'index de la touche cliquée (0 à 5)
            int keyId = dialog.getSelectedKeyId();

            //Injection de l'accord sur la touche dans l'interface
            m_MappingWidget->assignNotesToKey(keyId, notesAccord);

            //Synchronisation pour ne pas perdre l'accord si on change de preset juste après
            QList<QList<NoteAssignee>> mappingActuel = m_MappingWidget->getToutLeMapping();
            m_PresetWidget->onMappingChanged(mappingActuel);
        }
    });


    //Pré-écoute d'un Accord -> Moteur Audio ---
    // Le panneau droit n'ayant pas accès au moteur audio, il relaye la requête à la fenêtre principale
    connect(m_ChordBankWidget, &ChordBankWidget::previewChordRequested, this, [=](const QList<NoteAssignee>& notes) {
        emit playPreviewRequested(notes);
    });


    //Entrées/Sorties de fichiers
    //Délègue la sauvegarde et le chargement des fichiers globaux au MappingWidget
    connect(m_PresetWidget, &PresetWidget::saveRequested, m_MappingWidget, &MappingWidget::sauvegarderMappingFichier);
    connect(m_PresetWidget, &PresetWidget::openRequested, m_MappingWidget, &MappingWidget::ouvrirMappingFichier);
}
