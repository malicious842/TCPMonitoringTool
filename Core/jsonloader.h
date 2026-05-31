#pragma once

#include <QString>

class JsonLoader
{
public:
    bool load (const QString& path);

    QString machineName() const;
    QString ip()const;
    int port()const;

private:
    QString m_machineName;
    QString m_ip;
    int m_port;
};
