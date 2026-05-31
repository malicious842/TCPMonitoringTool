#include "jsonloader.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>

// JSONファイルを読み込んでIP/Portを内部変数に保存する
bool JsonLoader::load(const QString& path)
{
    //qDebug() << "path:" << path;
    //qDebug() << "exists:" << QFile::exists(path);
    QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
        {
            qDebug()<<"ファイル無しエラー";
            return false;
        }

    QByteArray jsonData = file.readAll();

    //qDebug() << "size:" << jsonData.size();
    //qDebug() << "raw:" << jsonData;

    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(jsonData, &err);

    //qDebug() << "error:" << err.errorString();
    //qDebug() << "offset:" << err.offset;

    if (doc.isNull()) {
        //qDebug() << "JSON parse failed";
        return false;
    }

    QJsonObject obj = doc.object();

    //qDebug() << "keys:" << obj.keys();

    m_machineName = obj["MachineName"].toString();
    m_ip = obj["IpAddress"].toString();
    m_port = obj["Port"].toInt();


    return true;
}

//ゲッター
QString JsonLoader::machineName() const
{
    return m_machineName;
}


QString JsonLoader::ip() const
{
    return m_ip;
}

int JsonLoader::port() const
{
    return m_port;
}