#include "PolyOrgueStudio.h"
#include "serialmanager.h"
#include <QMenuBar>
#include <QStatusBar>
#include <QApplication>
#include <QInputDialog>
#include <QActionGroup>
#include "editmusicwidget.h"
#include "instrumentlibrary.h"
#include "instrumenteditor.h"
#include "settingsdialog.h"

PolyOrgueStudio::PolyOrgueStudio(QWidget *parent) : QMainWindow(parent)
{
    //--WINDOW SETTINGS--//
    setWindowTitle("PolyOrgue Studio");
    resize(1920, 1080);
    setWindowState(Qt::WindowState::WindowMaximized);

    //--SERIAL MANAGER--//
    m_serialManager = new SerialManager(this);

    //--SOUND ENGINE MANAGER--//
    m_soundEngineManager = new SoundEngineManager(this);

    //--PANELS--//
    setupCentralLayout();

    //--PILE DE RETOUR(UNDO/REDO)--//
    m_undoStack = new QUndoStack(this);

    //--MENU BAR--//
    setupMenuBar();

    //--STATUS BAR--//
    setupStatusBar();

    //--CONNECT--//

    //Initialise le volume par défaut avec le volume du QDial (def = 50%)
    m_soundEngineManager->setVolume(m_leftPanel->getVolumeValue());

    //Met en place toutes les connexions
    setupConnexion();
}

//--SETUPS--//
void PolyOrgueStudio::setupMenuBar()
{
    //--MENU--//

    //--FILE--//
    QMenu *FileMenu = menuBar()->addMenu("Fichier");

    //Actions de Projet
    QAction *newAction = FileMenu->addAction("Nouveau projet");
    newAction->setShortcut(QKeySequence::New); // Ctrl+N
    connect(newAction, &QAction::triggered, this, &PolyOrgueStudio::nouveauProjet);

    QAction *openAction = FileMenu->addAction("Ouvrir un projet...");
    openAction->setShortcut(QKeySequence::Open); // Ctrl+O
    connect(openAction, &QAction::triggered, this, &PolyOrgueStudio::ouvrirProjet);

    QAction *saveAction = FileMenu->addAction("Sauvegarder le projet");
    saveAction->setShortcut(QKeySequence::Save); // Ctrl+S
    connect(saveAction, &QAction::triggered, this, &PolyOrgueStudio::sauvegarderProjet);

    QAction *saveAsAction = FileMenu->addAction("Sauvegarder sous...");
    saveAsAction->setShortcut(QKeySequence::SaveAs); // Ctrl+Shift+S
    connect(saveAsAction, &QAction::triggered, this, &PolyOrgueStudio::sauvegarderProjetSous);

    FileMenu->addSeparator();

    //--QUIT--//
    QAction *quitAction = FileMenu->addAction("Quitter");
    quitAction->setShortcut(QKeySequence::Quit); // Ctrl+Q
    connect(quitAction, &QAction::triggered, qApp, &QApplication::quit);

    //--SETTING--//
    QAction *settingsAction = FileMenu->addAction("Paramètres...");

    // Connexion de l'action à une fonction executée lors du clic
    connect(settingsAction, &QAction::triggered, this, [=]()
            {
                // Récupération des listes de périphériques branchés au moment du clic
                QStringList devicesAudio = m_soundEngineManager->getAudioDevices();
                QStringList portsSerie = m_serialManager->getAvailablePorts();

                // Instanciation de la fenêtre de paramètres
                SettingsDialog dialog(devicesAudio, portsSerie, m_isDarkMode, this);

                // Met à jour la carte son et le port série sélectionné
                connect(&dialog, &SettingsDialog::audioSettingsApplied, this, [=](int deviceIndex, int sampleRate, QString portCOM) {
                    m_soundEngineManager->applyAudioSettings(deviceIndex, sampleRate);
                    if (!portCOM.isEmpty()) {
                        m_serialManager->changerPortCOM(portCOM);
                    }
                });

                // Met à jour l'animation de défilement et le thème de l'application
                connect(&dialog, &SettingsDialog::visualSettingsApplied, this, [=](int scrollSpeed, QString theme) {

                    // Mise à jour de la vitesse des notes tombantes
                    m_middlePanel->getFallingNotesVisualizer()->setScrollSpeed(static_cast<float>(scrollSpeed));

                    // Bascule du thème de l'application
                    if (theme == "Sombre (Dark Mode)") {
                        m_isDarkMode = true;

                        // Application d'une feuille de style CSS globale pour le mode sombre (Nous évite de réécrire chaque style manuellement)
                        qApp->setStyleSheet(
                            "QWidget { background-color: #2b2b2b; color: #f1f1f1; }"
                            "QMenu { background-color: #333; color: white; }"
                            "QMenuBar { background-color: #1e1e1e; color: white; }"
                            "QPushButton { background-color: #3a3a3a; border: 1px solid #555; padding: 5px; border-radius: 3px; }"
                            "QPushButton:hover { background-color: #505050; }"
                            "QListWidget, QComboBox, QLineEdit, QSpinBox { background-color: #1e1e1e; border: 1px solid #555; }"
                            );
                    } else
                    {
                        m_isDarkMode = false;
                        // Suppression du style pour restaurer le thème clair natif du système d'exploitation
                        qApp->setStyleSheet("");
                    }
                });
                // Affichage modal de la fenêtre de paramètres
                dialog.exec();
            });

    //--EDIT--//
    QMenu *EditMenu = menuBar()->addMenu("Édition");

    // Création des actions Annuler/Rétablir
    QAction *undoAction = m_undoStack->createUndoAction(this, "Annuler");
    undoAction->setShortcut(QKeySequence::Undo); // Ctrl+Z

    QAction *redoAction = m_undoStack->createRedoAction(this, "Rétablir");
    redoAction->setShortcut(QKeySequence::Redo); // Ctrl+Y ou Ctrl+Shift+Z

    EditMenu->addAction(undoAction);
    EditMenu->addAction(redoAction);
    EditMenu->addSeparator();

    //--INSTRUMENT--//
    QMenu *InstrumentMenu = menuBar()->addMenu("Instrument");
        //--CONNECT INSTRUMENT--//
    QAction *connectInstrumentAction = InstrumentMenu->addAction("Connecter l'instrument");
    connect(connectInstrumentAction, &QAction::triggered, this, &PolyOrgueStudio::connectInstrument);
        //--OUVRIR LA BIBLIOTHÈQUE--//
    QAction *openLibraryAction = InstrumentMenu->addAction("Bibliothèque d'instruments...");
    connect(openLibraryAction, &QAction::triggered, this, &PolyOrgueStudio::ouvrirBibliotheque);
        //--EDITER L'INSTRUMENT--//
    QAction *editInstrumentAction = InstrumentMenu->addAction("Paramètres de l'instrument...");
    connect(editInstrumentAction, &QAction::triggered, this, [=]()
            {
                //On récupère la configuration actuelle
                Instrument actuel = m_soundEngineManager->getInstrumentActuel();

                //On ouvre l'éditeur
                InstrumentEditor editor(actuel, this);

                //Quand l'utilisateur clique sur Appliquer, on envoie ça au gestionnaire du moteur de son
                connect(&editor, &InstrumentEditor::instrumentApplique,
                        m_soundEngineManager, &SoundEngineManager::modifierInstrumentActuel);

                editor.exec();
            });

    //--MUSIC--//
    m_musicMenu = menuBar()->addMenu("Musique");
    m_musicMenu->setEnabled(false); // Désactivé tant qu'aucune partition n'est chargée

    // Affichage des notes défilantes
    m_fallingNotesAction = m_musicMenu->addAction("Notes Tombantes (Visuelles)");
    m_fallingNotesAction->setCheckable(true);
    m_fallingNotesAction->setChecked(true);

    m_musicMenu->addSeparator();

    //Contrôles de lecture
    m_playAction = m_musicMenu->addAction("▶ Jouer");
    m_playAction->setShortcut(QKeySequence(Qt::Key_P));

    m_stopAction = m_musicMenu->addAction("■ Stopper");
    m_stopAction->setShortcut(QKeySequence(Qt::Key_S));

    m_listenAction = m_musicMenu->addAction("🎧 Écouter");
    m_listenAction->setShortcut(QKeySequence(Qt::Key_L));

    //Contrôle de la partition

    //Play->Démarre uniquement l'animation visuelle
    connect(m_playAction, &QAction::triggered, this, [=]() {
        m_middlePanel->getFallingNotesVisualizer()->startMusic();
        statusBar()->showMessage("Lecture en cours...", 2000);
    });

    //Stop->Interrompt l'animation et l'audio
    connect(m_stopAction, &QAction::triggered, this, [=]() {
        m_middlePanel->getFallingNotesVisualizer()->stopMusic();
        statusBar()->showMessage("Lecture stoppée.", 2000);
    });

    //Listen->Démarre l'animation et demande au widget de générer l'audio (auto-play actif)
    connect(m_listenAction, &QAction::triggered, this, [=]() {
        m_middlePanel->getFallingNotesVisualizer()->startMusic(true);
    });

    m_musicMenu->addSeparator();

    //Configuration du comportement de jeu
    m_modeMenu = m_musicMenu->addMenu("Mode d'exécution");

    // QActionGroup pour avoir un comportement type bouton radio
    QActionGroup *modeGroup = new QActionGroup(this);

    // Mode Attente : La partition se met en pause si la note attendue n'est pas jouée
    QAction *modeAttente = m_modeMenu->addAction("Attente de l'utilisateur");
    modeAttente->setCheckable(true);
    modeGroup->addAction(modeAttente);

    // Mode Libre : La partition défile en continu
    QAction *modeLibre = m_modeMenu->addAction("Libre");
    modeLibre->setCheckable(true);
    modeGroup->addAction(modeLibre);

    // Application de la configuration par défaut au démarrage
    modeLibre->setChecked(true);
    m_middlePanel->getFallingNotesVisualizer()->setWaitMode(false);

    // Connexions pour basculer le moteur logique
    connect(modeLibre, &QAction::triggered, this, [=]() {
        m_middlePanel->getFallingNotesVisualizer()->setWaitMode(false);
    });

    connect(modeAttente, &QAction::triggered, this, [=]() {
        m_middlePanel->getFallingNotesVisualizer()->setWaitMode(true);
    });

    m_musicMenu->addSeparator();

    //Menu Editer
    m_editMusicAction = m_musicMenu->addAction("Éditer la musique");
    m_editMusicAction->setShortcut(QKeySequence(Qt::Key_E));

    //Instancie et affiche la fenêtre d'édition
    connect(m_editMusicAction, &QAction::triggered, this, [=]() {
        EditMusicWidget *editor = new EditMusicWidget();
        // Destruction automatique de l'objet C++ à la fermeture de la fenêtre
        editor->setAttribute(Qt::WA_DeleteOnClose);
        editor->show();
    });

    //--VIEW--//
    QMenu *ViewMenu = menuBar()->addMenu("Vues");

        //LEFT PANEL
    QMenu *leftMenu = ViewMenu->addMenu("Panneau Gauche");

            // L'action globale pour le panneau
    QAction *actionLeftAll = leftMenu->addAction("Afficher tout le panneau");
    actionLeftAll->setCheckable(true);
    actionLeftAll->setChecked(true);
    actionLeftAll->setShortcut(QKeySequence("Ctrl+L"));
    connect(actionLeftAll, &QAction::toggled, m_leftPanel, &QWidget::setVisible);

    leftMenu->addSeparator();

            // Les sous-actions individuelles (cacher volume et/ou menu performances)
    QAction *actionVolume = leftMenu->addAction("Afficher Section Volume");
    actionVolume->setCheckable(true);
    actionVolume->setChecked(true);
    connect(actionVolume, &QAction::toggled, m_leftPanel, &LeftPanel::setVolumeVisible);

    QAction *actionPerf = leftMenu->addAction("Afficher Section Contrôles (Sliders)");
    actionPerf->setCheckable(true);
    actionPerf->setChecked(true);
    connect(actionPerf, &QAction::toggled, m_leftPanel, &LeftPanel::setPerformanceVisible);

        //MIDDLE PANEL
    QMenu *middleMenu = ViewMenu->addMenu("Panneau Milieu");

            // L'action globale pour le panneau
    QAction *actionMiddeAll = middleMenu->addAction("Afficher tout le panneau");
    actionMiddeAll->setCheckable(true);
    actionMiddeAll->setChecked(true);
    actionMiddeAll->setShortcut(QKeySequence("Ctrl+M"));
    connect(actionMiddeAll, &QAction::toggled, m_middlePanel, &QWidget::setVisible);

    middleMenu->addSeparator();

            //Cacher le Falling Notes
    QAction *actionFallingNotes = middleMenu->addAction("Afficher Notes défilantes");
    actionFallingNotes->setCheckable(true);
    actionFallingNotes->setChecked(true);
    connect(actionFallingNotes, &QAction::toggled, m_middlePanel, &MiddlePanel::SetFallingNoteVisualiserVisible);

            //Cacher la Visualisation des notes
    QAction *actionVisualiser = middleMenu->addAction("Afficher Visualisation des notes");
    actionVisualiser->setCheckable(true);
    actionVisualiser->setChecked(true);
    connect(actionVisualiser, &QAction::toggled, m_middlePanel, &MiddlePanel::SetNoteVisualiserVisible);

        //RIGHT PANEL
    QMenu *rightMenu = ViewMenu->addMenu("Panneau Droit");

            // L'action globale pour le panneau
    QAction *actionRightAll = rightMenu->addAction("Afficher tout le panneau");
    actionRightAll->setCheckable(true);
    actionRightAll->setChecked(true);
    actionRightAll->setShortcut(QKeySequence("Ctrl+R"));
    connect(actionRightAll, &QAction::toggled, m_rightPanel, &QWidget::setVisible);

    rightMenu->addSeparator();

            //Cache/Affiche le Mapping
    QAction *actionMapping = rightMenu->addAction("Afficher Configuration du Mapping");
    actionMapping->setCheckable(true);
    actionMapping->setChecked(true);
    connect(actionMapping, &QAction::toggled, m_rightPanel, &RightPanel::setMappingVisible);

            //Cache/Affiche les Presets
    QAction *actionPreset = rightMenu->addAction("Afficher Sélection Pré-réglages");
    actionPreset->setCheckable(true);
    actionPreset->setChecked(true);
    connect(actionPreset, &QAction::toggled, m_rightPanel, &RightPanel::setPresetVisible);

            //Cache/Affiche le Chord widget
    QAction *actionChord = rightMenu->addAction("Afficher Génénérateur d'accord");
    actionChord->setCheckable(true);
    actionChord->setChecked(true);
    connect(actionChord, &QAction::toggled, m_rightPanel, &RightPanel::setChordsVisible);

    //--HELP--//
    QMenu *HelpMenu = menuBar()->addMenu("Aide");

    QAction *docAction = HelpMenu->addAction("Documentation");
    docAction->setShortcut(QKeySequence::HelpContents); //F1
    connect(docAction, &QAction::triggered, this, &PolyOrgueStudio::ouvrirDocumentation);

    HelpMenu->addSeparator();

    QAction *aboutAction = HelpMenu->addAction("À propos de PolyOrgue Studio...");
    connect(aboutAction, &QAction::triggered, this, &PolyOrgueStudio::afficherAPropos);

}

void PolyOrgueStudio::setupStatusBar()
{
    //Label permettant de gérer l'état de la connexion
    QLabel *connectionLabel = new QLabel(this);

    //État par défaut au lancement
    connectionLabel->setText("<span style='color: red;'>●</span> Instrument Déconnecté");

    //On ajoute ce label de façon permanente dans la barre d'état
    statusBar()->addWidget(connectionLabel);

    //Affichage de la connexion/déconnexion
    connect(m_serialManager, &SerialManager::connectionStatusChanged, this, [=](bool connected)
            {
                if (connected) {
                    connectionLabel->setText("<span style='color: #00FF00;'>●</span> Instrument Connecté");
                } else {
                    connectionLabel->setText("<span style='color: red;'>●</span> Instrument Déconnecté");
                }
            });

    //Si échec de connexion
    connect(m_serialManager, &SerialManager::errorOccurred, this, [=](const QString &errorMsg)
            {
                //Debug en console
                qDebug() << "Erreur interceptée :" << errorMsg;
                //Retour UI
                statusBar()->showMessage("Impossible de se connecter", 3000);
            });
}

void PolyOrgueStudio::setupCentralLayout()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Instanciation des panneaux
    m_leftPanel   = new LeftPanel(this);
    m_middlePanel = new MiddlePanel(this);
    m_rightPanel  = new RightPanel(this);

    // On prend un ratio (1 : 1.5 : 1)
    mainLayout->addWidget(m_leftPanel, 10);
    mainLayout->addWidget(m_middlePanel, 15);
    mainLayout->addWidget(m_rightPanel, 10);
}

void PolyOrgueStudio::setupConnexion()
{
    //Connexion entre le changement d'état d'une touche dans le moteur de son avec l'état visuel des touches
    connect(m_soundEngineManager, &SoundEngineManager::noteStateChanged, this, [=](int index, bool estPresse) {

        //Allume/Éteint la touche
        m_middlePanel->getVisualizer()->setNoteActive(index, estPresse);

        //Crée/Arrête le bloc de couleur
        m_middlePanel->getFallingNotesVisualizer()->setNoteActive(index, estPresse);

    });

    //Connexion qui envoie les données du port série vers le moteur audio pour récupérer l'état des notes
    connect(m_serialManager, &SerialManager::dataReceived, this, [=](const QByteArray& data) {
        m_tramePhysique = data; // On retient ce que font tes vrais doigts

        QByteArray trameFusionnee = m_tramePhysique;

        // On vérifie s'il y a des notes virtuelles en cours
        // Si la timeline joue une note, elle a la priorité et s'ajoute au notes joués manuellement
        if (m_trameVirtuelle.size() >= 6) {
            for(int i = 0; i < 6; ++i) {
                if (m_trameVirtuelle[i] == '0') {
                    trameFusionnee[i] = '0';
                }
            }
        }
        //On envoie les données au moteur de son
        m_soundEngineManager->onDataReceived(trameFusionnee);
    });

    //Fonction lambda qui permet de charger une musique (Utilisé dans le MusicWidget et le chargement de projet)
    auto chargerMusique = [=](const MusicTrack& track, bool estUnePreEcoute = false) {

        //Construction de l'instrument
        QJsonObject instObj = track.instrumentSettings;
        if (!instObj.isEmpty()) {
            WaveType wave = static_cast<WaveType>(instObj["waveform"].toInt(0));

            if (wave == WAVE_CUSTOM) {
                Instrument instFichier;
                instFichier.I_iD = instObj["iD"].toString();
                instFichier.I_nom = instObj["nom"].toString();
                instFichier.I_waveform = wave;
                instFichier.I_isDefault = false;

                QJsonArray harmArray = instObj["harmonics"].toArray();
                int maxHarmonics = qMin(harmArray.size(), 8);
                for (int j = 0; j < maxHarmonics; ++j) {
                    instFichier.I_harmonicVolumes[j] = static_cast<float>(harmArray[j].toDouble());
                }
                if (maxHarmonics == 0) instFichier.I_harmonicVolumes[0] = 1.0f;

                instFichier.I_attackTimeMs = instObj["attackTimeMs"].toDouble(10.0);
                instFichier.I_releaseTimeMs = instObj["releaseTimeMs"].toDouble(300.0);
                instFichier.I_sustainTimeMs = instObj["sustainTimeMs"].toDouble(0.0);
                instFichier.I_sustainInfinite = instObj["sustainInfinite"].toBool(true);
                instFichier.I_enableDetuning = instObj["enableDetuning"].toBool(false);

                m_soundEngineManager->chargerInstrumentProjet(instFichier);
            } else {
                QList<Instrument> biblio = m_soundEngineManager->getTousLesInstruments();
                int indexASelectionner = 0;
                for (int i = 0; i < biblio.size(); ++i) {
                    if (biblio[i].I_waveform == wave && biblio[i].I_isDefault) {
                        indexASelectionner = i;
                        break;
                    }
                }
                m_soundEngineManager->selectionnerInstrument(indexASelectionner);
            }
        }

        //Chargement du mapping
        QJsonArray mappingArray = track.mappingSettings;
        for (int i = 0; i < mappingArray.size() && i < 6; ++i) {
            QJsonArray notesArray = mappingArray[i].toArray();
            QList<NoteAssignee> notesDeLaTouche;
            QList<float> frequencesPures;

            for (const QJsonValue& val : notesArray) {
                QJsonObject noteObj = val.toObject();
                NoteAssignee n;
                n.nom = noteObj["nom"].toString();
                n.frequence = noteObj["frequence"].toDouble();

                notesDeLaTouche.append(n);
                frequencesPures.append(n.frequence);
            }
            m_soundEngineManager->updateMapping(i, frequencesPures);
            m_rightPanel->getMappingWidget()->assignNotesToKey(i, notesDeLaTouche);
        }

        //Chargement de volume + reverb
        QJsonObject leftObj = track.leftPanelSettings;
        if (!leftObj.isEmpty()) {
            m_leftPanel->setVolumeValue(leftObj["volume"].toInt(50));
            m_leftPanel->setReverbValue(leftObj["reverb"].toInt(0));
            m_leftPanel->setReverbTimeValue(leftObj["reverbTime"].toInt(1000));
        }

        //Chargement de la partition
        QList<VisualNote> vraiePartition;
        for (const QJsonValue& val : track.partitionData) {
            QJsonObject noteObj = val.toObject();
            VisualNote vNote;
            vNote.toucheIndex = noteObj["touche"].toInt();
            vNote.startTimeMs = noteObj["tempsDepartMs"].toInt();
            vNote.durationMs = noteObj["dureeMs"].toInt();
            vraiePartition.append(vNote);
        }

        m_middlePanel->getFallingNotesVisualizer()->chargerPartition(vraiePartition);

        //Si ce n'est pas une pré-écoute on active le menu
        if (!estUnePreEcoute) {
            m_musiqueActive = track;

            //On dégrise le menu principal
            m_musicMenu->setEnabled(true);

            //On vérifie si la musique contient une partition
            bool HasNotes = !track.partitionData.isEmpty();

            //On grise ou on active les options visuelles
            m_fallingNotesAction->setEnabled(HasNotes);
            m_playAction->setEnabled(HasNotes);
            m_stopAction->setEnabled(HasNotes);
            m_listenAction->setEnabled(HasNotes);
            m_modeMenu->setEnabled(HasNotes);

            m_editMusicAction->setEnabled(true);
        }
    };

    //Fonction lambda qui permet de lancer l'éditeur avec la musique actuellement sélectionné (utilisé pour le MusicWidget et le MenuBar)
    auto lancerEditeurMusique = [=](const MusicTrack& trackToEdit = MusicTrack())
    {
        EditMusicWidget *editor = new EditMusicWidget(trackToEdit);
        editor->setAttribute(Qt::WA_DeleteOnClose);

        //On récupère les presets
        QStringList noms = m_rightPanel->getPresetWidget()->getListeNomsPresets();
        editor->mettreAJourListePresets(noms);

        //Connexion permettant de récupérer la liste de notes du preset sélectionné
        connect(editor, &EditMusicWidget::demandeDonneesPreset, this, [=](int index) {
            QList<QList<NoteAssignee>> lesNotes = m_rightPanel->getPresetWidget()->getMappingData(index);
            editor->appliquerMappingPreset(lesNotes);
        });

        //Connexion permettant d'avoir accès à la sélection d'un instrument pour la musique
        connect(editor, &EditMusicWidget::demandeChoixInstrument, this, [=]() {
            InstrumentLibrary *libWindow = new InstrumentLibrary(m_soundEngineManager, editor);
            libWindow->setAttribute(Qt::WA_DeleteOnClose);

            //modale
            libWindow->setWindowModality(Qt::WindowModal);

            connect(libWindow, &InstrumentLibrary::instrumentSelected, this, [=](int index) {
                QList<Instrument> tousLesInst = m_soundEngineManager->getTousLesInstruments();
                if (index >= 0 && index < tousLesInst.size()) {
                    editor->appliquerInstrument(tousLesInst[index]);
                }
                libWindow->accept();
            });

            libWindow->show();
        });

        //Connexion permttant de valider les modifications d'une musique
        connect(editor, &EditMusicWidget::trackEdited, this, [=](const MusicTrack& updatedTrack) {

            //On met à jour la playlist et le tableau dans le panneau de droite
            m_rightPanel->getMusicWidget()->sauvegarderModification(trackToEdit, updatedTrack);

            //Si c'est la musique qui est ajouté au projet, on la met à jour
            if (m_musiqueActive.nom == trackToEdit.nom) {
                m_musiqueActive = updatedTrack;
            }

            statusBar()->showMessage("Musique modifiée : " + updatedTrack.nom, 3000);
        });

        //Connexion pour l'enregistrement en direct
        connect(m_soundEngineManager, &SoundEngineManager::noteStateChanged,
                editor, &EditMusicWidget::onNoteEvent);

        editor->show();
    };

    //--LEFT PANEL--//

    //Connexion qui permet de changer le shift de l'octave
    connect(m_leftPanel, &LeftPanel::octaveChanged,
            m_soundEngineManager, &SoundEngineManager::setGlobalOctave);

    //Connexion permettant de récupérer le pourcentage de révebération
    connect(m_leftPanel, &LeftPanel::reverbChanged,
            m_soundEngineManager, &SoundEngineManager::setGlobalReverb);

    //Connexion permettant de récupérer le temps de la réverbération
    connect(m_leftPanel, &LeftPanel::ReverbtimeChanged,
            m_soundEngineManager, &SoundEngineManager::setReverbTime);

    //Connexion permettant d'activer le mode musique si une musique est chargé dans l'éditeur
    connect(m_rightPanel->getMusicWidget(), &MusicWidget::loadMusicRequested,
            this, &PolyOrgueStudio::activerModeMusique);

    //Connexion qui gère le volume
    connect(m_leftPanel, &LeftPanel::volumeChanged,
            m_soundEngineManager, &SoundEngineManager::setVolume);

    //==================//

    //--RIGHT PANEL--//

    //Connexion qui permet d'afficher sur la bar de status sur une musique a était chargé dans le projet
    connect(m_rightPanel->getMusicWidget(), &MusicWidget::loadMusicRequested,
            this, [=](const MusicTrack& track) {
                // false = ce n'est pas une pré-écoute
                chargerMusique(track, false);
                statusBar()->showMessage("Session mise à jour : " + track.nom, 3000);
            });

    //Connexion qui permet d'afficher sur la bar de status sur une musique a était chargé pour une pré-écoute
    connect(m_rightPanel->getMusicWidget(), &MusicWidget::listenMusicRequested,
            this, [=](const MusicTrack& track) {

                // true = c'est une pré-écoute
                chargerMusique(track, true);

                //Timer de 50ms pour laisser le temps à la ram de charger la partition
                QTimer::singleShot(50, this, [=]() {
                    m_middlePanel->getFallingNotesVisualizer()->startMusic(true);
                });

                statusBar()->showMessage("Pré-écoute en cours : " + track.nom, 3000);
            });

    //Connexion qui gère le mapping des touches entre le Moteur de son et le mapping widget
    connect(m_rightPanel->getMappingWidget(), &MappingWidget::mappingUpdated,
            this, [=](int indexTouche, QList<NoteAssignee> notes)
            {
                //On crée une liste vide pour les fréquences pures
                QList<float> frequencesPures;

                //On extrait uniquement la fréquence de chaque note
                for (const NoteAssignee& note : notes) {
                    frequencesPures.append(note.frequence);
                }

                //On donne cette liste au moteur audio
                m_soundEngineManager->updateMapping(indexTouche, frequencesPures);
            });

    //Connexion qui gère la lecture de la preview d'un accord
    connect(m_rightPanel, &RightPanel::playPreviewRequested, this, [=](const QList<NoteAssignee>& notes) {

        //liste de floats des fréquences
        QList<float> frequencesPures;
        for(const NoteAssignee& note : notes) {
            frequencesPures.append(note.frequence);
        }

        m_soundEngineManager->jouerPreview(frequencesPures);

    });

    //Connexion qui permet de lanceur l'éditeur de musique
    connect(m_rightPanel->getMusicWidget(), &MusicWidget::editMusicRequested,
            this, [=](const MusicTrack& track) {
                lancerEditeurMusique(track);
            });

    //==================//

    //--MIDDLE PANEL--//

    //Connexion qui permet de jouer le son automatiquement
    connect(m_middlePanel->getFallingNotesVisualizer(), &FallingNotesWidget::autoPlayNote,
            this, [=](int toucheIndex, bool active) {

                // On modifie la touche concernée ('0' = pressé, '1' = relâché)
                m_trameVirtuelle[toucheIndex] = active ? '0' : '1';

                // On refait la même fusion avant d'envoyer
                QByteArray trameFusionnee = m_tramePhysique;
                if(trameFusionnee.isEmpty() || trameFusionnee.size() < 6) {
                    trameFusionnee = "111111"; // Sécurité
                }

                for(int i = 0; i < 6; ++i) {
                    if (m_trameVirtuelle[i] == '0') {
                        trameFusionnee[i] = '0';
                    }
                }

                m_soundEngineManager->onDataReceived(trameFusionnee);
            });
    //==================//

    //--MENU BAR--//
    //Connexion permettant d'ouvrir l'éditeur de musique à partir de la barre de menu
    connect(m_editMusicAction, &QAction::triggered, this, [=]() {
        lancerEditeurMusique(m_musiqueActive);
    });
    //==================//
}

//--SLOTS--//

void PolyOrgueStudio::connectInstrument()
{
    //TENTATIVE AUTOMATIQUE
    if (m_serialManager->autoConnect()) {
        QMessageBox::information(this, "Succès", "Instrument détecté et connecté automatiquement");
        // Tu peux aussi griser l'action du menu pour éviter de cliquer deux fois :
        // connectInstrumentAction->setEnabled(false);
        return;
    }

    //SI Échec de l'auto-détection
    QStringList listePorts;
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        listePorts << info.portName() + " (" + info.description() + ")";
    }

    if (listePorts.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Aucun appareil USB n'est branché à l'ordinateur.");
        return;
    }

    //Fenêtre pour le choix manuel
    bool ok;
    QString choix = QInputDialog::getItem(this, "Connexion manuelle",
                                          "Détection automatique échouée.\nVeuillez choisir le port de votre instrument :",
                                          listePorts, 0, false, &ok);

    if (ok && !choix.isEmpty()) {
        //On prend le nom du port
        QString portName = choix.split(" ").first();

        // On tente la connexion manuelle (Attention au baudrate, def = 115 200)
        if (m_serialManager->connectToPort(portName, BAUD_RATE)) {
            QMessageBox::information(this, "Succès", "Instrument connecté avec succès sur " + portName);
        } else {
            QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir ce port. Vérifiez qu'il n'est pas utilisé ailleurs.");
        }
    }
}

void PolyOrgueStudio::ouvrirBibliotheque()
{
    // On passe le pointeur du manager du moteur de son
    InstrumentLibrary libDialog(m_soundEngineManager, this);

    int indexActuel = m_soundEngineManager->getIndexInstrumentActuel();
    libDialog.setInstrumentActif(indexActuel);

    connect(&libDialog, &InstrumentLibrary::instrumentSelected,
            m_soundEngineManager, &SoundEngineManager::selectionnerInstrument);

    libDialog.exec();
}

void PolyOrgueStudio::activerModeMusique()
{
    //On dégrise le menu Musique en haut
    m_musicMenu->setEnabled(true);

    statusBar()->showMessage("Mode Musique activé, Appuyez sur Musique > Jouer", 3000);
}

//--MENU FILE--//

void PolyOrgueStudio::nouveauProjet()
{
    // ==========================================
    // ARRÊT DE LA MUSIQUE ET NETTOYAGE VISUEL
    // ==========================================
    m_middlePanel->getFallingNotesVisualizer()->stopMusic();
    m_middlePanel->getFallingNotesVisualizer()->chargerPartition({}); // Efface la partition
    m_musicMenu->setEnabled(false); // Grise les boutons Play/Stop/Listen

    // ==========================================
    // REMISE À ZÉRO DU PANNEAU GAUCHE
    // ==========================================
    m_leftPanel->setVolumeValue(50);
    m_leftPanel->setOctaveShift(0);
    m_leftPanel->setReverbValue(0);
    m_leftPanel->setReverbTimeValue(500);

    // ==========================================
    // REMISE À ZÉRO DU MOTEUR AUDIO
    // ==========================================

    // On efface tous les instruments customisés de la mémoire
    m_soundEngineManager->supprimerInstrumentsPersonnalises();

    // On s'assure de bien re-sélectionner l'instrument par défaut (Preset 0)
    m_soundEngineManager->selectionnerInstrument(0);

    // ==========================================
    // REMISE À ZÉRO DU PANNEAU DROIT (MAPPING & PRESETS)
    // ==========================================
    QList<QList<NoteAssignee>> mappingVide;
    for(int i=0; i<6; i++) {
        mappingVide.append(QList<NoteAssignee>());
    }
    m_rightPanel->getMappingWidget()->chargerMappingComplet(mappingVide);
    m_rightPanel->getPresetWidget()->clearAllPresets();

    // ==========================================
    // NETTOYAGE DES WIDGETS
    // ==========================================

    // Vide la liste des musiques chargées
    m_rightPanel->getMusicWidget()->viderSession();

    // Réinitialise le générateur d'accords (menus déroulants)
    m_rightPanel->getChordWidget()->resetValeursParDefaut();

    // ==========================================
    // GESTION DU FICHIER
    // ==========================================
    m_currentProjectPath = "";
    statusBar()->showMessage("Nouveau projet créé", 3000);
}

void PolyOrgueStudio::sauvegarderProjetSous()
{
    QString fileName = QFileDialog::getSaveFileName(this,"Sauvegarder le Projet","","Projet PolyOrgue (*.Polyproj)");

    if (fileName.isEmpty()) return;

    m_currentProjectPath = fileName;
    sauvegarderProjet();
}

void PolyOrgueStudio::sauvegarderProjet()
{
    if (m_currentProjectPath.isEmpty()) {
        sauvegarderProjetSous();
        return;
    }

    QJsonObject objetPrincipal;

    //Sauvegarde du Panneau Gauche
    QJsonObject leftPanelData;
    leftPanelData["volume"] = m_leftPanel->getVolumeValue();
    leftPanelData["octave"] = m_leftPanel->getOctaveShift();
    leftPanelData["reverb"] = m_leftPanel->getReverbValue();
    leftPanelData["reverbTime"] = m_leftPanel->getReverbTimeValue();
    objetPrincipal["leftPanel"] = leftPanelData;


    //Sauvegarde de l'Instrument actuel
    QJsonObject instrumentData;
    Instrument instActuel = m_soundEngineManager->getInstrumentActuel();

    instrumentData["iD"] = instActuel.I_iD;
    instrumentData["nom"] = instActuel.I_nom;
    instrumentData["waveform"] = static_cast<int>(instActuel.I_waveform);

    //Sauvegarde du tableau des 8 harmoniques
    QJsonArray harmonicsArray;
    for (int i = 0; i < 8; ++i) {
        harmonicsArray.append(instActuel.I_harmonicVolumes[i]);
    }
    instrumentData["harmonicVolumes"] = harmonicsArray;

    instrumentData["attackTimeMs"] = instActuel.I_attackTimeMs;
    instrumentData["releaseTimeMs"] = instActuel.I_releaseTimeMs;
    instrumentData["sustainInfinite"] = instActuel.I_sustainInfinite;
    instrumentData["sustainTimeMs"] = instActuel.I_sustainTimeMs;
    instrumentData["enableDetuning"] = instActuel.I_enableDetuning;
    instrumentData["formatBits"] = instActuel.I_formatBits;
    instrumentData["isDefault"] = instActuel.I_isDefault;

    objetPrincipal["instrument"] = instrumentData;


    //Sauvegarde du Mapping
    QJsonArray mappingArray;
    QList<QList<NoteAssignee>> currentMapping = m_rightPanel->getMappingWidget()->getToutLeMapping();

    for (int i = 0; i < 6; ++i) {
        QJsonArray notesTouche;
        for (const NoteAssignee& note : currentMapping[i]) {
            QJsonObject objetNote;
            objetNote["nom"] = note.nom;
            objetNote["frequence"] = note.frequence;
            notesTouche.append(objetNote);
        }
        mappingArray.append(notesTouche);
    }
    objetPrincipal["mapping"] = mappingArray;


    //Sauvegarde des presets
    QJsonArray presetsArray = m_rightPanel->getPresetWidget()->savePresetsToJson();
    objetPrincipal["presets"] = presetsArray;


    //Sauvegarde des Instruments Custom
    QJsonArray customInstArray;
    QList<Instrument> customs = m_soundEngineManager->getInstrumentsPersonnalises();
    // Force le conteneur à être vu comme une référence constante stricte
    const QList<Instrument>& customsConstRef = customs;

    for (const Instrument& inst : customsConstRef) {
        QJsonObject instObj;
        instObj["iD"] = inst.I_iD;
        instObj["nom"] = inst.I_nom;
        instObj["waveform"] = static_cast<int>(inst.I_waveform);

        QJsonArray harmArr;
        for (int i = 0; i < 8; ++i) harmArr.append(inst.I_harmonicVolumes[i]);
        instObj["harmonicVolumes"] = harmArr;

        instObj["attackTimeMs"] = inst.I_attackTimeMs;
        instObj["releaseTimeMs"] = inst.I_releaseTimeMs;
        instObj["sustainInfinite"] = inst.I_sustainInfinite;
        instObj["sustainTimeMs"] = inst.I_sustainTimeMs;
        instObj["enableDetuning"] = inst.I_enableDetuning;
        instObj["formatBits"] = inst.I_formatBits;
        instObj["isDefault"] = false;

        customInstArray.append(instObj);
    }
    objetPrincipal["customInstruments"] = customInstArray;


    //Sauvegarde des Musiques
    QJsonArray musicsArray = m_rightPanel->getMusicWidget()->saveSessionToJson();
    objetPrincipal["musiques"] = musicsArray;


    //Écriture du fichier
    QJsonDocument document(objetPrincipal);
    QFile file(m_currentProjectPath);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        file.write(document.toJson());
        file.close();
        statusBar()->showMessage("Projet sauvegardé", 3000);
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible de sauvegarder le fichier.");
    }
}

//Ouvre et charge un projet complet depuis un fichier JSON (.Polyproj)
//Restaure l'intégralité de l'environnement de travail : mixage, assignations,
//presets, instruments personnalisés et bibliothèques musicales.
void PolyOrgueStudio::ouvrirProjet()
{
    //Sélection et vérification du fichier
    QString fileName = QFileDialog::getOpenFileName(this, "Ouvrir un Projet", "", "Projet PolyOrgue (*.Polyproj)");
    if (fileName.isEmpty()) return; // L'utilisateur a annulé

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible de lire le fichier.");
        return;
    }

    //Lecture des données
    QByteArray donneesFichier = file.readAll();
    file.close();

    QJsonDocument document = QJsonDocument::fromJson(donneesFichier);
    if (!document.isObject()) {
        QMessageBox::critical(this, "Erreur", "Le fichier projet est corrompu ou invalide.");
        return;
    }

    QJsonObject objetPrincipal = document.object();

    // Réinitialiser le projet pour pouvoir charger correctement le projet
    nouveauProjet();

    //Restauration de l'interface de mixage (leftpanel)
    if (objetPrincipal.contains("leftPanel")) {
        QJsonObject leftPanelData = objetPrincipal["leftPanel"].toObject();
        m_leftPanel->setVolumeValue(leftPanelData["volume"].toInt());
        m_leftPanel->setOctaveShift(leftPanelData["octave"].toInt());
        m_leftPanel->setReverbValue(leftPanelData["reverb"].toInt());
        m_leftPanel->setReverbTimeValue(leftPanelData["reverbTime"].toInt());
    }

    //Restauration du mapping
    if (objetPrincipal.contains("mapping")) {
        QJsonArray mappingArray = objetPrincipal["mapping"].toArray();
        QList<QList<NoteAssignee>> nouveauMapping;

        for (int i = 0; i < mappingArray.size(); ++i) {
            QList<NoteAssignee> listeNotes;
            QJsonArray notesTouche = mappingArray[i].toArray();

            for (int j = 0; j < notesTouche.size(); ++j) {
                QJsonObject objetNote = notesTouche[j].toObject();
                NoteAssignee note;
                note.nom = objetNote["nom"].toString();
                note.frequence = objetNote["frequence"].toDouble();
                listeNotes.append(note);
            }
            nouveauMapping.append(listeNotes);
        }
        // Injection de la configuration dans le widget
        m_rightPanel->getMappingWidget()->chargerMappingComplet(nouveauMapping);
    }

    //Restauration des presets
    if (objetPrincipal.contains("presets")) {
        QJsonArray presetsArray = objetPrincipal["presets"].toArray();
        m_rightPanel->getPresetWidget()->loadPresetsFromJson(presetsArray);
    }

    //Restauration de la bibliothèque d'instruments
    if (objetPrincipal.contains("customInstruments")) {
        QJsonArray customArray = objetPrincipal["customInstruments"].toArray();
        for (int i = 0; i < customArray.size(); ++i) {
            QJsonObject instData = customArray[i].toObject();
            Instrument inst;

            inst.I_iD = instData["iD"].toString();
            inst.I_nom = instData["nom"].toString();
            inst.I_waveform = static_cast<WaveType>(instData["waveform"].toInt());

            if (instData.contains("harmonicVolumes")) {
                QJsonArray harmonicsArray = instData["harmonicVolumes"].toArray();
                for (int j = 0; j < 8 && j < harmonicsArray.size(); ++j) {
                    inst.I_harmonicVolumes[j] = harmonicsArray[j].toDouble();
                }
            }

            inst.I_attackTimeMs = instData["attackTimeMs"].toDouble();
            inst.I_releaseTimeMs = instData["releaseTimeMs"].toDouble();
            inst.I_sustainInfinite = instData["sustainInfinite"].toBool();
            inst.I_sustainTimeMs = instData["sustainTimeMs"].toDouble();
            inst.I_enableDetuning = instData["enableDetuning"].toBool();
            inst.I_formatBits = instData["formatBits"].toInt();
            inst.I_isDefault = false;

            m_soundEngineManager->chargerInstrumentProjet(inst);
        }
    }

    //Restauration de l'instrument actif
    if (objetPrincipal.contains("instrument")) {
        QJsonObject instData = objetPrincipal["instrument"].toObject();
        Instrument instRestaure;

        instRestaure.I_iD = instData["iD"].toString();
        instRestaure.I_nom = instData["nom"].toString();
        instRestaure.I_waveform = static_cast<WaveType>(instData["waveform"].toInt());

        if (instData.contains("harmonicVolumes")) {
            QJsonArray harmonicsArray = instData["harmonicVolumes"].toArray();
            for (int i = 0; i < 8 && i < harmonicsArray.size(); ++i) {
                instRestaure.I_harmonicVolumes[i] = harmonicsArray[i].toDouble();
            }
        }

        instRestaure.I_attackTimeMs = instData["attackTimeMs"].toDouble();
        instRestaure.I_releaseTimeMs = instData["releaseTimeMs"].toDouble();
        instRestaure.I_sustainInfinite = instData["sustainInfinite"].toBool();
        instRestaure.I_sustainTimeMs = instData["sustainTimeMs"].toDouble();
        instRestaure.I_enableDetuning = instData["enableDetuning"].toBool();
        instRestaure.I_formatBits = instData["formatBits"].toInt();
        instRestaure.I_isDefault = instData["isDefault"].toBool();

        // forcer cet instrument comme actif
        m_soundEngineManager->chargerInstrumentProjet(instRestaure);
    }

    //Restauration de la session musicale
    if (objetPrincipal.contains("musiques")) {
        QJsonArray musicsArray = objetPrincipal["musiques"].toArray();
        m_rightPanel->getMusicWidget()->loadSessionFromJson(musicsArray);
    }

    //Finalisation pour le projet
    m_currentProjectPath = fileName;
    statusBar()->showMessage("Projet chargé avec succès", 3000);
}

//--MENU AIDE--//
// =======================================================

void PolyOrgueStudio::afficherAPropos()
{
    QMessageBox::about(this, "À propos",
                       "<h2>PolyOrgue Studio</h2>"
                       "<p><b>Version :</b> 1.0.1 Stable</p>"
                       "<p><b>Développeur :</b> Killian Blondeau (3A GPSE)</p>"
                       "<p><b>Établissement :</b> Polytech Orléans</p>"
                       "<p><i>Application réalisée dans le cadre du projet instrument 2026.</i></p>"
                       "<hr>"
                       "<p><small>Tous droits réservés © 2026.</small></p>"
                       );
}

void PolyOrgueStudio::ouvrirDocumentation()
{
    // On construit le chemin absolu vers le fichier index.html
    // applicationDirPath() renvoie le dossier où se trouve le .exe
    QString docPath = QCoreApplication::applicationDirPath() + "/doc/index.html";

    // On vérifie si le fichier existe vraiment sur l'ordinateur
    if (QFile::exists(docPath)) {
        // Le fichier existe, on l'ouvre dans le navigateur web
        QDesktopServices::openUrl(QUrl::fromLocalFile(docPath));
    } else {
        // Le fichier est introuvable
        QMessageBox::critical(this, "Erreur",
                              "Impossible de trouver la documentation locale.\n\n"
                              "Vérifiez que le dossier 'doc' est bien présent dans le même répertoire que le logiciel.");
    }
}





