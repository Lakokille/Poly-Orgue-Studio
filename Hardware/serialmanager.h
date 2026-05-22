#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QStringList>

//Gestionnaire de communication série (UART)
class SerialManager : public QObject {
    Q_OBJECT
public:
    explicit SerialManager(QObject *parent = nullptr);
    ~SerialManager();

    // --- Contrôle de la connexion ---

    // Ouvre le port spécifié à la vitesse donnée
    bool connectToPort(const QString &portName, int baudRate = QSerialPort::Baud9600);

    // Ferme le port actif
    void disconnectPort();

    // Transmet des octets bruts au matériel
    void sendData(const QByteArray &data);

    // --- Configuration ---

    // Retourne les ports COM actuellement branchés
    QStringList getAvailablePorts() const;

    // Assigne un nouveau port cible
    void changerPortCOM(const QString& nouveauPort);

    // Cherche et connecte le premier port valide disponible
    bool autoConnect();

signals:
    // Données entrantes disponibles
    void dataReceived(const QByteArray &data);

    // Mise à jour de l'état de la liaison
    void connectionStatusChanged(bool connected);

    // Erreur de communication ou déconnexion
    void errorOccurred(const QString &errorMessage);

private slots:
    // Lit le buffer d'entrée de QSerialPort
    void onReadyRead();

    // Capture les exceptions matérielles
    void onErrorOccurred(QSerialPort::SerialPortError error);

private:
    // Instance de contrôle matériel qui utilise QSerialPort
    QSerialPort *m_serialPort;
};

#endif // SERIALMANAGER_H
