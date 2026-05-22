#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QListWidget>
#include <QStackedWidget>
#include <QSpinBox>

//Fenêtre des paramètres généraux de l'application
class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(const QStringList& audioDevices, const QStringList& serialPorts, bool isDarkMode = false, QWidget *parent = nullptr);

signals:
    // Transmet la configuration audio et matérielle
    void audioSettingsApplied(int deviceIndex, int sampleRate, QString portCOM);

    // Transmet la configuration de l'interface graphique
    void visualSettingsApplied(int scrollSpeed, QString theme);

private slots:
    // Valide les choix de l'utilisateur et émet les signaux
    void applySettings();

private:
    // --- Structure de la fenêtre ---
    QListWidget *m_menuList;
    QStackedWidget *m_stackedPages;

    // --- Widgets : Page Matériel et Son ---
    QComboBox *m_deviceCombo;
    QComboBox *m_sampleRateCombo;
    QComboBox *m_serialCombo;

    // --- Widgets : Page Interface ---
    QSpinBox *m_scrollSpeedSpin;
    QComboBox *m_themeCombo;

    // Met à jour les couleurs de la fenêtre selon le thème
    void appliquerStyle(bool modeSombre);
};

#endif // SETTINGSDIALOG_H
