#pragma once
#include <QObject>
#include <QModbusTcpClient>

class ModbusClient:public QObject
{
    Q_OBJECT
public:explicit
    ModbusClient(QObject* parent= nullptr);
    void connectToServer(const QString& ip,int port);
    void disconnectFromServer();
    void readHoldingRegister(int slaveId,int startAddress,int count);

private:
    QModbusTcpClient* client;


signals:
    void connectionStateChanged(bool connected);
    void registerDataReady(int address, quint16 value);
};

