#include "LeftPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

LeftPanel::LeftPanel(QWidget *parent) : QWidget(parent)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(new QLabel("<h2>Configuration</h2>"), 0, Qt::AlignCenter);

    //CONTROLE DU VOLUME
    m_volumeContainer = new QWidget();
    QVBoxLayout *volLayout = new QVBoxLayout(m_volumeContainer);
    volLayout->setContentsMargins(0, 0, 0, 0);

    volLayout->addWidget(new QLabel("<b>VOLUME PRINCIPAL</b>"), 0, Qt::AlignCenter);

    QHBoxLayout *dialLayout = new QHBoxLayout();
    m_volumeDial = new QDial();
    m_volumeDial->setMinimumSize(150, 150);
    m_volumeDial->setNotchesVisible(true);
    m_volumeDial->setValue(50); // Valeur par défaut au milieu (50%)

    //Cadran avec les indicateurs Min/Max
    dialLayout->addStretch();
    dialLayout->addWidget(new QLabel("Min"), 0, Qt::AlignBottom);
    dialLayout->addWidget(m_volumeDial);
    dialLayout->addWidget(new QLabel("Max"), 0, Qt::AlignBottom);
    dialLayout->addStretch();

    volLayout->addLayout(dialLayout);
    volLayout->addStretch();

    mainLayout->addWidget(m_volumeContainer, 1);

    // Transmission directe de la valeur au moteur audio
    connect(m_volumeDial, &QDial::valueChanged, this, &LeftPanel::volumeChanged);


    //SELECTION DES SLIDERS
    m_performanceContainer = new QWidget(this);
    QHBoxLayout *perfLayout = new QHBoxLayout(m_performanceContainer);

    //Slider pour le changement rapide d'Octave ---
    QVBoxLayout *octaveLayout = new QVBoxLayout();
    octaveLayout->addWidget(new QLabel("<b>OCTAVE</b>", this), 0, Qt::AlignCenter);

    m_octaveSlider = new QSlider(Qt::Vertical, this);
    m_octaveSlider->setRange(-3, 3);
    m_octaveSlider->setValue(0);

    //1 cran = 1 octave
    m_octaveSlider->setTickPosition(QSlider::TicksBothSides);
    m_octaveSlider->setTickInterval(1);
    m_octaveSlider->setSingleStep(1);
    m_octaveSlider->setPageStep(1);

    m_octaveValueLabel = new QLabel("0", this);
    m_octaveValueLabel->setAlignment(Qt::AlignCenter);
    m_octaveValueLabel->setStyleSheet("font-weight: bold; color: #2980b9; font-size: 14px;");

    octaveLayout->addWidget(m_octaveSlider, 1, Qt::AlignHCenter);
    octaveLayout->addWidget(m_octaveValueLabel, 0, Qt::AlignCenter);

    connect(m_octaveSlider, &QSlider::valueChanged, this, &LeftPanel::updateOctaveLabel);
    connect(m_octaveSlider, &QSlider::valueChanged, this, &LeftPanel::octaveChanged);

    perfLayout->addLayout(octaveLayout);

    //Slider de la force de la Reverb
    QVBoxLayout *reverbLayout = new QVBoxLayout();
    reverbLayout->addWidget(new QLabel("<b>REVERB</b>", this), 0, Qt::AlignCenter);

    m_reverbSlider = new QSlider(Qt::Vertical, this);
    m_reverbSlider->setRange(0, 80);
    m_reverbSlider->setValue(0);

    m_reverbValueLabel = new QLabel("0 %", this);
    m_reverbValueLabel->setAlignment(Qt::AlignCenter);
    m_reverbValueLabel->setStyleSheet("font-weight: bold; color: #27ae60; font-size: 14px;");

    reverbLayout->addWidget(m_reverbSlider, 1, Qt::AlignHCenter);
    reverbLayout->addWidget(m_reverbValueLabel, 0, Qt::AlignCenter);

    connect(m_reverbSlider, &QSlider::valueChanged, this, &LeftPanel::updateReverbLabel);
    connect(m_reverbSlider, &QSlider::valueChanged, this, &LeftPanel::reverbChanged);

    perfLayout->addLayout(reverbLayout);

    //Slider durée de la reverb
    QVBoxLayout *timeLayout = new QVBoxLayout();
    timeLayout->addWidget(new QLabel("<b>DURÉE</b>", this), 0, Qt::AlignCenter);

    m_timeSlider = new QSlider(Qt::Vertical, this);
    m_timeSlider->setRange(100, 5000); // Plage de 100ms à 5s
    m_timeSlider->setValue(500);       // Défaut : 500ms

    m_timeValueLabel = new QLabel("0.5 s", this);
    m_timeValueLabel->setAlignment(Qt::AlignCenter);
    m_timeValueLabel->setStyleSheet("font-weight: bold; color: #8e44ad; font-size: 14px;");

    timeLayout->addWidget(m_timeSlider, 1, Qt::AlignHCenter);
    timeLayout->addWidget(m_timeValueLabel, 0, Qt::AlignCenter);

    connect(m_timeSlider, &QSlider::valueChanged, this, &LeftPanel::updateReverbTimeLabel);
    connect(m_timeSlider, &QSlider::valueChanged, this, &LeftPanel::ReverbtimeChanged);

    perfLayout->addLayout(timeLayout);

    mainLayout->addWidget(m_performanceContainer, 2);
}

//Fonctions de mise à jour de l'affichage
void LeftPanel::updateOctaveLabel(int value)
{
    if (value > 0) {
        m_octaveValueLabel->setText(QString("+%1").arg(value));
    } else {
        m_octaveValueLabel->setText(QString::number(value));
    }
}

void LeftPanel::updateReverbLabel(int value)
{
    m_reverbValueLabel->setText(QString("%1 %").arg(value));
}

void LeftPanel::updateReverbTimeLabel(int value)
{
    // Conversion des millisecondes traitées par le moteur en secondes lisibles sur l'interface
    float secondes = value / 1000.0f;
    m_timeValueLabel->setText(QString::number(secondes, 'f', 1) + " s");
}
