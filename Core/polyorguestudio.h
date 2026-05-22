#ifndef POLYORGUESTUDIO_H
#define POLYORGUESTUDIO_H

//QT
#include <QMainWindow>
#include <QHBoxLayout>
#include <QTimer>
#include <QLabel>
#include <QFileDialog>
#include <QMessageBox>
#include <QKeySequence>
//Retour
#include <QUndoStack>
//Aide
#include <QDesktopServices>
#include <QUrl>
//Musique Menu
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

//UI
#include "leftpanel.h"
#include "middlepanel.h"
#include "rightpanel.h"

//Hardware
#include "serialmanager.h"

//Audio
#include "soundenginemanager.h"

#define BAUD_RATE 115200

//Fonction principale du programme elle regroupe et assemble tout les éléments ensemble
class PolyOrgueStudio : public QMainWindow
{
    Q_OBJECT

public:
    //Constructeur, pas besoin de destructeur tout est géré par Qt
    explicit PolyOrgueStudio(QWidget *parent = nullptr);

public slots:
    //Fonction pour connecter l'instrument
    void connectInstrument();
    //Fonction permettant d'ouvrir la bibliotèque d'instruments
    void ouvrirBibliotheque();
    //Fonction permettant d'activer le mode musique du menu supérieur
    void activerModeMusique();

private slots:

    //Fonctions MENU_FILE
    void nouveauProjet();
    void ouvrirProjet();
    void sauvegarderProjet();
    void sauvegarderProjetSous();
    //Fonction MENU_AIDE
    void afficherAPropos();
    void ouvrirDocumentation();

private:

    //--INITIALISATION--//
    //Fonction qui gère l'initialisation de la barre de menu supérieure
    void setupMenuBar();
    //Fonction qui gère l'initialisation de la barre de Status
    void setupStatusBar();
    //Fonciton qui gère l'initialisation des trois panels
    void setupCentralLayout();
    //Fonction qui gère toutes les connexions
    void setupConnexion();

    //Pointeurs vers nos panels
    LeftPanel   *m_leftPanel;
    MiddlePanel *m_middlePanel;
    RightPanel  *m_rightPanel;

    //Classe permettant la gestion de l'interface USB
    SerialManager *m_serialManager;

    //Classe Permettant de gérer le moteur sonore
    SoundEngineManager *m_soundEngineManager;

    //Chemin du projet actuel
    QString m_currentProjectPath;

    //Pile d'annulation (Annuler/Rétablir)
    QUndoStack *m_undoStack;

    //On a besoin seulement d'un pointeur sur ce menu car il intérragit avec notre classe musicwidget
    QMenu *m_musicMenu;

    //Trame virtuelle pour la lecture automatique
    QByteArray m_trameVirtuelle = "111111";
    QByteArray m_tramePhysique = "111111";

    //Par défaut, l'application démarre en mode clair
    bool m_isDarkMode = false;

    //Pour gérer le menu musique, on a besoin des actions qui lui sont affectés
    QAction *m_fallingNotesAction;
    QAction *m_playAction;
    QAction *m_stopAction;
    QAction *m_listenAction;
    QMenu   *m_modeMenu;
    QAction *m_editMusicAction;

    MusicTrack m_musiqueActive; // La musique actuellement chargée ou sélectionnée
};

#endif // POLYORGUESTUDIO_H
