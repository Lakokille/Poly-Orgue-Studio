#include "settingsdialog.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>

SettingsDialog::SettingsDialog(const QStringList& audioDevices, const QStringList& serialPorts, bool isDarkMode, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Paramètres de PolyOrgue Studio");
    resize(600, 400); // Fenêtre un peu plus grande pour le nouveau design

    //STRUCTURE PRINCIPALE
    QHBoxLayout *mainLayout = new QHBoxLayout(this);

    m_menuList = new QListWidget(this);
    m_menuList->setFixedWidth(150);

    m_menuList->setObjectName("MenuParametres");

    m_stackedPages = new QStackedWidget(this);

    //--SONORE & MATÉRIEL--//
    QWidget *audioPage = new QWidget();
    QVBoxLayout *audioLayout = new QVBoxLayout(audioPage);

    // Titre de la section
    QLabel *audioTitle = new QLabel("<h2>Paramètres Audio</h2>");
    audioTitle->setAlignment(Qt::AlignCenter);
    audioLayout->addWidget(audioTitle);
    audioLayout->addSpacing(15);

    //Périphérique Audio
    audioLayout->addWidget(new QLabel("<b>Périphérique de sortie :</b>"));
    m_deviceCombo = new QComboBox();
    m_deviceCombo->addItems(audioDevices);
    m_deviceCombo->setMinimumHeight(30);
    audioLayout->addWidget(m_deviceCombo);

    audioLayout->addSpacing(10);

    //Fréquence d'échantillonnage
    audioLayout->addWidget(new QLabel("<b>Fréquence d'échantillonnage :</b>"));
    m_sampleRateCombo = new QComboBox();
    m_sampleRateCombo->addItems({"44100", "48000", "96000"});
    m_sampleRateCombo->setCurrentText("48000");
    m_sampleRateCombo->setMinimumHeight(30);
    audioLayout->addWidget(m_sampleRateCombo);

    audioLayout->addSpacing(10);

    //Port Série
    audioLayout->addWidget(new QLabel("<b>Port Série (Instrument USB) :</b>"));
    m_serialCombo = new QComboBox();
    m_serialCombo->addItems(serialPorts);
    if(serialPorts.isEmpty()) m_serialCombo->addItem("Aucun port détecté");
    m_serialCombo->setMinimumHeight(30);
    audioLayout->addWidget(m_serialCombo);

    audioLayout->addStretch();

    m_stackedPages->addWidget(audioPage);
    m_menuList->addItem("🎵 Sonore");

    //--VISUEL--//
    QWidget *visualPage = new QWidget();
    QFormLayout *visualLayout = new QFormLayout(visualPage);

    m_scrollSpeedSpin = new QSpinBox();
    m_scrollSpeedSpin->setRange(1, 20);
    m_scrollSpeedSpin->setValue(5);
    m_scrollSpeedSpin->setSuffix(" px/frame");

    m_themeCombo = new QComboBox();
    m_themeCombo->addItems({"Clair (Défaut)", "Sombre (Dark Mode)"});

    m_themeCombo->setCurrentIndex(isDarkMode ? 1 : 0);

    visualLayout->addRow(new QLabel("<b>Vitesse du Visualiseur :</b>"), m_scrollSpeedSpin);
    visualLayout->addRow(new QLabel("<b>Thème de l'interface :</b>"), m_themeCombo);

    m_stackedPages->addWidget(visualPage);
    m_menuList->addItem("👁️ Visuel");

    //BOUTONS OK / ANNULER
    QVBoxLayout *rightSideLayout = new QVBoxLayout();
    rightSideLayout->addWidget(m_stackedPages);

    QHBoxLayout *buttonsLayout = new QHBoxLayout();
    QPushButton *btnOk = new QPushButton("Appliquer", this);
    QPushButton *btnCancel = new QPushButton("Annuler", this);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(btnOk);
    buttonsLayout->addWidget(btnCancel);

    rightSideLayout->addLayout(buttonsLayout);

    // Assemblage
    mainLayout->addWidget(m_menuList);
    mainLayout->addLayout(rightSideLayout);

    //CONNEXIONS
    connect(m_menuList, &QListWidget::currentRowChanged, m_stackedPages, &QStackedWidget::setCurrentIndex);
    connect(btnOk, &QPushButton::clicked, this, &SettingsDialog::applySettings);
    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);

    m_menuList->setCurrentRow(0);

    //GESTION DU STYLE (CLAIR / SOMBRE)
    btnOk->setStyleSheet("background-color: #27ae60; color: white; font-weight: bold; border: none; border-radius: 4px; padding: 6px 15px;");
    btnCancel->setStyleSheet("background-color: #95a5a6; color: white; font-weight: bold; border: none; border-radius: 4px; padding: 6px 15px;");

    //On applique le style en fonction de ce qu'a demandé la fenêtre principale
    appliquerStyle(isDarkMode);

    connect(m_themeCombo, &QComboBox::currentTextChanged, this, [=](const QString &texte) {
        appliquerStyle(texte == "Sombre (Dark Mode)");
    });
}
void SettingsDialog::applySettings()
{
    // On émet le signal pour le Son
    int sampleRate = m_sampleRateCombo->currentText().toInt();
    QString portCOM = m_serialCombo->currentText();
    if (portCOM == "Aucun port détecté") portCOM = "";

    emit audioSettingsApplied(m_deviceCombo->currentIndex(), sampleRate, portCOM);

    // On émet le signal pour le Visuel
    emit visualSettingsApplied(m_scrollSpeedSpin->value(), m_themeCombo->currentText());

    accept();
}

void SettingsDialog::appliquerStyle(bool modeSombre)
{
    if (modeSombre) {
        // --- THEME SOMBRE ---
        this->setStyleSheet(
            "QDialog { background-color: #2b2b2b; color: #ecf0f1; font-family: 'Segoe UI', sans-serif; }"
            "QListWidget#MenuParametres { background-color: #202020; color: #ecf0f1; border: none; outline: none; }"
            "QListWidget#MenuParametres::item { padding: 12px 10px; border-radius: 4px; }"
            "QListWidget#MenuParametres::item:selected { background-color: #2980b9; color: white; }"
            "QListWidget#MenuParametres::item:hover:!selected { background-color: #3a3a3a; }"
            "QLabel { color: #ecf0f1; }"
            "QComboBox, QSpinBox { background-color: #3c3f41; color: white; border: 1px solid #555; border-radius: 4px; padding: 5px; }"
            "QComboBox::drop-down { border-left: 1px solid #555; width: 25px; }"
            "QComboBox QAbstractItemView { background-color: #3c3f41; color: white; selection-background-color: #2980b9; }"
            );
    } else {
        // --- THEME CLAIR ---
        this->setStyleSheet(
            "QDialog { background-color: #f8f9fa; }"
            "QLabel { color: #2c3e50; font-size: 12px; }"
            "QListWidget#MenuParametres { background-color: #ecf0f1; border: none; border-right: 1px solid #bdc3c7; font-size: 14px; font-weight: bold; outline: none; }"
            "QListWidget#MenuParametres::item { padding: 12px 10px; border-radius: 4px; }"
            "QListWidget#MenuParametres::item:hover { background-color: #dcdde1; }"
            "QListWidget#MenuParametres::item:selected { background-color: #2980b9; color: white; }"
            "QComboBox, QSpinBox { border: 1px solid #bdc3c7; border-radius: 4px; padding: 6px 10px; background-color: white; color: #2c3e50; font-size: 12px; }"
            "QComboBox:hover, QSpinBox:hover { border: 1px solid #3498db; }"
            );
    }
    m_menuList->setSpacing(8);
}
