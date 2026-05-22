#ifndef MUSICWIDGET_H
#define MUSICWIDGET_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QJsonObject>
#include <QJsonArray>
#include <QMenu>
#include <QAction>
#include <QJsonArray>
#include <QJsonObject>

//Structure de données représentant un morceau complet (Format .PolyMus)
struct MusicTrack {
    QString filePath;
    QString nom;
    QString description;
    bool hasFallingNotes;

    // --- Configuration au chargement du morceau ---
    QJsonObject leftPanelSettings;
    QJsonObject instrumentSettings;
    QJsonArray mappingSettings;

    // Séquence des notes à jouer
    QJsonArray partitionData;
};

//Widget de gestion de la liste des fichiers musicaux
class MusicWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MusicWidget(QWidget *parent = nullptr);

    // Vide la liste de lecture actuelle
    void viderSession();

    // Exporte la liste de lecture pour la sauvegarde du projet (.PolyProj)
    QJsonArray saveSessionToJson() const;

    // Restaure une liste de lecture depuis un projet chargé
    void loadSessionFromJson(const QJsonArray& arrayMusiques);

signals:
    // Demande le chargement du morceau dans le moteur principal
    void loadMusicRequested(const MusicTrack& track);

    // Demande la lecture audio de prévisualisation
    void listenMusicRequested(const MusicTrack& track);

    // Demande l'ouverture du morceau dans l'éditeur
    void editMusicRequested(const MusicTrack& track);

private slots:
    // --- Actions de l'interface ---
    void onAddButtonClicked();
    void onNewButtonClicked();
    void onOpenButtonClicked();
    void onSaveButtonClicked();
    void onEditButtonClicked();
    void onLibraryButtonClicked();
    void onDeleteButtonClicked();
    void onClearButtonClicked();

    // Affiche le menu contextuel du clic droit sur le tableau
    void showContextMenu(const QPoint &pos);

public slots:

    void onListenButtonClicked();

    // Remplace une ancienne version d'un morceau par sa nouvelle version éditée
    void sauvegarderModification(const MusicTrack& ancienneTrack, const MusicTrack& nouvelleTrack);

private:
    // --- Composants d'interface ---
    QTableWidget *m_musicTable;

    QPushButton *m_btnNew;
    QPushButton *m_btnOpen;
    QPushButton *m_btnSave;
    QPushButton *m_btnLibrary;
    QPushButton *m_btnListen;
    QPushButton *m_btnAdd;

    // Liste des morceaux actuellement chargés dans le widget
    QList<MusicTrack> m_playlist;
};

#endif // MUSICWIDGET_H
