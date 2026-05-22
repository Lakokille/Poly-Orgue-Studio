#ifndef PRESETWIDGET_H
#define PRESETWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QList>
#include <QString>
#include <QJsonObject>
#include <QJsonArray>

//Structure associant un nom de note à sa fréquence physique
struct NoteAssignee {
    QString nom;
    float frequence;

    bool operator==(const NoteAssignee& autre) const {
        return (nom == autre.nom && frequence == autre.frequence);
    }
};

//Données complètes d'un préréglage
struct Preset
{
    int m_PresetId;
    QString m_Name;

    // Configuration des notes pour chaque touche matérielle (liste de listes)
    QList<QList<NoteAssignee>> m_MappingTouches;
};

//Gestionnaire visuel des préréglages de mapping
class PresetWidget : public QWidget
{
    Q_OBJECT

public:
    // Limite du nombre de préréglages
    static constexpr int MAX_PRESETS = 6;

    explicit PresetWidget(QWidget *parent = nullptr);

    // Retourne la liste des noms des préréglages actuellement créés
    QStringList getListeNomsPresets() const;

    // Exporte les préréglages pour la sauvegarde
    QJsonArray savePresetsToJson() const;

    // Restaure les préréglages depuis un fichier de sauvegarde
    void loadPresetsFromJson(const QJsonArray& array);

    // Réinitialise la mémoire système pour démarrer un nouveau projet vide
    void clearAllPresets();

signals:
    // Indique un changement de préréglage actif
    void presetSelected(int presetId);

    // Transmet une demande utilisateur de sauvegarde globale
    void saveRequested();

    // Transmet une demande utilisateur de chargement global
    void openRequested();

public slots:
    // Actualise la mémoire du préréglage actif après une modification dans le MappingWidget
    void onMappingChanged(const QList<QList<NoteAssignee>>& newData);

    //Actions sur les presets
    void addPreset();
    void deletePreset();
    void renamePreset();

    // Retourne la configuration complète d'un préréglage spécifique
    QList<QList<NoteAssignee>> getMappingData(int presetId) const;

private:
    //--Données internes--//
    Preset m_Presets[MAX_PRESETS];
    int m_IdSelected = -1;
    int m_ActiveCount = 0;

    //--INTERFACE--//
    QPushButton *m_PresetButtons[MAX_PRESETS];
    QPushButton *m_ButtonPlus;

    QLabel *m_LabelDescription;
    QLabel *m_Title;

    QPushButton *m_ButtonSave;
    QPushButton *m_ButtonOpen;

    // Synchronise l'état visuel des boutons avec les données en mémoire
    void updateUI();
};

#endif // PRESETWIDGET_H
