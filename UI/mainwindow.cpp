#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QTcpSocket>
#include <QDateTime>
#include <QTableWidget>

//コンストラクタ
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    modbusClient = new ModbusClient(this);

    //jsonロード　ここにパスを入れる
    QString path =
        QCoreApplication::applicationDirPath()
        + "/Resources/config.json";
    //jsonロード
    loader.load(path);

    //タイマー生成
    timer = new QTimer(this);
    timer->setInterval(1000);


    //ラベル関連
    ui->MachineNameLabel->setText(loader.machineName()+"監視モニター");
    ui->IPLabel->setText("：" + loader.ip());
    ui->PortLabel->setText("：" + QString::number(loader.port()));
    //接続した時のふるまい
    connect(modbusClient,&ModbusClient::connectionStateChanged,this,[=](bool connected)
            {
                if (!connectionState.update(connected))
                    return;

                if (connected)
                {
                    ui->StatusLabel->setText("Connected");
                    ui->StatusLabel->setStyleSheet("font-size: 20px; color: lime; font-weight: bold;");
                    addLog(loader.ip(), "Connected");
                }
                else
                {
                    ui->StatusLabel->setText("Disconnected");
                    ui->StatusLabel->setStyleSheet("font-size: 20px; color:red; font-weight: bold;");
                    addLog(loader.ip(), "Disconnected");
                }
            });

    tcp = new TcpClient(this);

    //接続ボタンを押したら
    connect(ui->Connect, &QPushButton::clicked, this, [=]() {
        modbusClient->connectToServer(loader.ip(),
        loader.port());
        tcp->connectToServer(loader.ip(), loader.port());
    });
    //切断ボタン押したら
    connect(ui->Disconnect,&QPushButton::clicked,this,[=](){
        modbusClient->disconnectFromServer();
        clearRegisterTable(); //テーブルクリア
    });

    //レジスターテーブル関連
    ui->RegisterTable->setColumnCount(2);
    QStringList registerheaders;
    registerheaders << "Address" << "Value";
    ui->RegisterTable->setHorizontalHeaderLabels(registerheaders);
    ui->RegisterTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->LogTable->setEditTriggers(QAbstractItemView::NoEditTriggers);//編集禁止

    //ログテーブル関連
    ui->LogTable->setColumnCount(3);
    QStringList logheaders;
    logheaders<<"Time"<<"IP"<<"Status";
    ui->LogTable->setHorizontalHeaderLabels(logheaders);
    ui->LogTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->LogTable->scrollToBottom();


    //タイマー → Modbus読み取り
    connect(timer, &QTimer::timeout, this, [=]()
            {
                modbusClient->readHoldingRegister(
                    1,   // slaveId
                    0,   // startAddress
                    10   // count
                    );
            });

    //Modbus → UI更新
    connect(modbusClient,
            &ModbusClient::registerDataReady,
            this,
            [=](int address, quint16 value)
            {
                updateRegisterTable(address, value);
            });

    //接続状態 → タイマー制御
    connect(modbusClient,
            &ModbusClient::connectionStateChanged,
            this,
            [=](bool connected)
            {
                if (connected)
                    timer->start();
                else
                    timer->stop();
            });
}
//レジスタテーブルの更新
void MainWindow::updateRegisterTable(int address, quint16 value)
{
    //差分チェック
    if (lastValues.contains(address) &&
        lastValues[address] == value)
    {
        return;
    }

    //値更新
    lastValues[address] = value;
    //行数確保
    if (ui->RegisterTable->rowCount() <= address)
    {
        ui->RegisterTable->setRowCount(address + 1);
    }

    //Address列
    ui->RegisterTable->setItem(address, 0,new QTableWidgetItem(QString::number(address)));

    //Value列
    ui->RegisterTable->setItem(address, 1,new QTableWidgetItem(QString::number(value)));
}
//レジスターテーブルクリア
void MainWindow::clearRegisterTable()
{
    ui->RegisterTable->clearContents();
    ui->RegisterTable->setRowCount(0);
    lastValues.clear();
}

//ログ追加
void MainWindow::addLog(QString ip,QString status)
{
    int row =ui->LogTable->rowCount();
    QString time = QDateTime::currentDateTime().toString("hh:mm:ss");

    ui->LogTable->insertRow(row);
    ui->LogTable->setItem(row, 0,new QTableWidgetItem(time));

    ui->LogTable->setItem(row, 1,new QTableWidgetItem(ip));

    ui->LogTable->setItem(row, 2,new QTableWidgetItem(status));
}

MainWindow::~MainWindow()
{
    delete ui;
}