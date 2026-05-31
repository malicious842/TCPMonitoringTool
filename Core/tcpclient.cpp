#include "TcpClient.h"
#include <QDebug>

TcpClient::TcpClient(QObject *parent)
    : QObject(parent),
    socket(new QTcpSocket(this))
{
    // 接続成功
    connect(socket, &QTcpSocket::connected, this, [=]() {
        qDebug() << "接続：";
        emit connected();
    });

    // 切断
    connect(socket, &QTcpSocket::disconnected, this, [=]() {
        qDebug()<<"切断：";
        emit disconnected();
    });

    // 受信
    connect(socket, &QTcpSocket::readyRead, this, [=]() {
        QByteArray data = socket->readAll();
        emit received(data);
    });

    // エラー
    connect(socket, &QTcpSocket::errorOccurred, this, [=](QAbstractSocket::SocketError) {
        qDebug() << "TCP ERROR:";
        emit errorOccurred(socket->errorString());
    });
}

void TcpClient::connectToServer(const QString& ip, int port)
{
    socket->connectToHost(ip, port);
}

void TcpClient::disconnectFromServer()
{
    socket->disconnectFromHost();
}

void TcpClient::sendData(const QByteArray& data)
{
    socket->write(data);
}