#include "SerialManager.h"
#include <QDebug>

SerialManager::SerialManager(QObject *parent) : QObject(parent) {
    //Initialisation du membre privé
    m_serialPort = new QSerialPort(this);

    //Connexion des signaux du port série vers les slots internes
    connect(m_serialPort, &QSerialPort::readyRead, this, &SerialManager::onReadyRead);
    connect(m_serialPort, &QSerialPort::errorOccurred, this, &SerialManager::onErrorOccurred);
}

SerialManager::~SerialManager() {
    //On ferme le port si on quitte le logiciel
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
    }
}

QStringList SerialManager::getAvailablePorts() const {
    //Ici on ne fait que récupérer la liste des noms de ports disponibles
    QStringList portNames;
    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        portNames.append(info.portName());
    }
    return portNames;
}

//Fonction mise à jour pendant la 1.0.1 (fusion de connectToPort et de ChangerPortCom)
bool SerialManager::connectToPort(const QString &portName, int baudRate)
{
    // Si un port est déjà ouvert, on le ferme
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
        emit connectionStatusChanged(false);
    }

    // --- CONFIGURATION ---
    m_serialPort->setPortName(portName);
    m_serialPort->setBaudRate(baudRate);
    m_serialPort->setDataBits(QSerialPort::Data8);
    m_serialPort->setParity(QSerialPort::NoParity);
    m_serialPort->setStopBits(QSerialPort::OneStop);
    m_serialPort->setFlowControl(QSerialPort::NoFlowControl);

    // --- TENTATIVE DE CONNEXION ---
    if (m_serialPort->open(QIODevice::ReadWrite)) {
        qDebug() << "Connecté au port :" << portName;
        emit connectionStatusChanged(true);
        return true;
    } else {
        qDebug() << "Erreur sur le port :" << portName << "-" << m_serialPort->errorString();
        emit connectionStatusChanged(false); // Récupéré de changerPortCOM
        emit errorOccurred(m_serialPort->errorString());
        return false;
    }
}

void SerialManager::disconnectPort() {
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
        qDebug() << "Port déconnecté.";
        emit connectionStatusChanged(false);
    }
}

void SerialManager::sendData(const QByteArray &data) {
    if (m_serialPort->isOpen())
    {
        //On envoie les données si le port est ouvert
        m_serialPort->write(data);
    }
    else
    {
        emit errorOccurred("Impossible d'envoyer : le port n'est pas ouvert.");
    }
}

// --- SLOTS INTERNES ---

void SerialManager::onReadyRead() {
// Tant qu'il y a une ligne complète à lire (terminée par \n car c'est un println sur l'arduino)
while (m_serialPort->canReadLine()) {
    QByteArray data = m_serialPort->readLine();

    //debug console que visible que en mode debug
    //qDebug() << "Ligne complète lue par SerialManager :" << data;

    emit dataReceived(data);
}
}

void SerialManager::onErrorOccurred(QSerialPort::SerialPortError error) {
    if (error != QSerialPort::NoError) {
        emit errorOccurred(m_serialPort->errorString());
        // En cas d'erreur, on met à jour le statut
        if (error == QSerialPort::ResourceError) {
            disconnectPort();
        }
    }
}

void SerialManager::changerPortCOM(const QString& nouveauPort)
{
    //On appel désormais la fonction connectToPort au lieu d'avoir une logique similaire mais répété
    connectToPort(nouveauPort, QSerialPort::Baud115200);
}

bool SerialManager::autoConnect()
{
    if (m_serialPort->isOpen()) {
        m_serialPort->close();
        emit connectionStatusChanged(false); // On prévient qu'on s'est déconnecté
    }

    const auto infos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &info : infos) {
        QString desc = info.description().toLower();
        QString manu = info.manufacturer().toLower();

        // Qt::CaseInsensitive pour ignorer les majuscules/minuscules, le but ici est de rechercher une esp32
        //même si celle que nous utilisons utilise un driver classique (CP210/CH340),
        //nous pouvons également gérer les nouvelles esp32 avec le driver ch9102
        if (desc.contains("cp210", Qt::CaseInsensitive) ||
            manu.contains("silicon labs", Qt::CaseInsensitive) ||
            desc.contains("ch340", Qt::CaseInsensitive) ||
            desc.contains("ch9102", Qt::CaseInsensitive) ||
            manu.contains("wch", Qt::CaseInsensitive) ||
            manu.contains("espressif", Qt::CaseInsensitive) ||
            desc.contains("uart bridge", Qt::CaseInsensitive))
        {
            m_serialPort->setPortName(info.portName());
            m_serialPort->setBaudRate(QSerialPort::Baud115200);

            if (m_serialPort->open(QIODevice::ReadWrite)) {
                qDebug() << "Instrument détecté avec succès sur le port :" << info.portName();
                emit connectionStatusChanged(true);

                return true;
            }
        }
    }
    return false;
}
