#ifndef MAINWINDOW_COPY_H
#define MAINWINDOW_COPY_H

#include <QMainWindow>
#include <QTimer>
#include <QMap>
#include "tcpclient.h"
#include "jsonloader.h"
#include "modbusclient.h"
#include "connectionstatemanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;


private:
    Ui::MainWindow *ui;
    TcpClient *tcp;
    JsonLoader loader;
    QTimer *timer;
    ModbusClient* modbusClient;
    QMap<int, quint16> lastValues;
    ConnectionStateManager connectionState;

    void updateRegisterTable(int address, quint16 value);
    void clearRegisterTable();
    void addLog(QString ip, QString status);

};
#endif // MAINWINDOW_COPY_H
