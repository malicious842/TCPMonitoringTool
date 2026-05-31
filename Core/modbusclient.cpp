#include "modbusclient.h"
#include <QDebug>
#include <QVariant>

#include <QModbusDataUnit>
#include <QModbusReply>

//コンストラクタ
ModbusClient::ModbusClient(QObject *parent)
    :QObject(parent)
{
    //Modbus TCPクライアント生成
    client = new QModbusTcpClient(this);

    //接続できているかどうかのsignal
    connect(client,&QModbusClient::stateChanged,this,[this](QModbusDevice::State state)
            {emit connectionStateChanged(state == QModbusDevice::ConnectedState);});

    //通信状態が変化した時の通知
    connect(client,
            &QModbusClient::stateChanged,
            this,
            [](QModbusDevice::State state)
            {
                qDebug()<<"State:"<<state;
            });

    //エラー発生時の通知
    connect(client,
            &QModbusClient::errorOccurred,
            this,
            [](QModbusDevice::Error error)
            {
                qDebug()<<"Error"<<error;
            });
}
//Modbus TCPサーバへ接続
void ModbusClient::connectToServer(const QString &ip,int port)
{
    //接続先IPアドレス設定
    client ->setConnectionParameter(
        QModbusDevice::NetworkAddressParameter,ip
        );

    //接続先ポート設定
    client->setConnectionParameter(
        QModbusDevice::NetworkPortParameter,port
        );

    //接続開始
    if(client->connectDevice())
    {
        qDebug() << "接続要求送信";
    }
    else
    {
        qDebug() << client->errorString();
    }
}
//切断
void ModbusClient::disconnectFromServer()
{
    client->disconnectDevice();
}

// レジスタの値読取り
void ModbusClient::readHoldingRegister(
    int slaveId,        //スレーヴID(識別に使う)
    int startAddress,   // 読み取り開始アドレス
    int count)          // 読み取り個数
{

    QModbusDataUnit readUnit(
        QModbusDataUnit::HoldingRegisters,
        startAddress,
        count);

    if (auto *reply = client->sendReadRequest(readUnit,slaveId))
    {
        // 応答受信完了時に呼ばれる
        connect(reply,&QModbusReply::finished,this,[this,reply,startAddress]()
        {
            // 通信成功
            if (reply->error() == QModbusDevice::NoError)
            {
                // 応答データ取得
                const QModbusDataUnit unit = reply->result();

                for (qsizetype i = 0;i < unit.valueCount();++i)
                {
                    int address = startAddress + i;
                    quint16 value = unit.value(i);

                    emit registerDataReady(address, value);
                }
            }
            else
            {
                // 通信失敗
                qDebug()<< "Read Error:"<< reply->errorString();
            }
            reply->deleteLater();
        });
    }
}