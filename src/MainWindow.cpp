#include "MainWindow.h"
#include <QDateTime>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), usbDevice(new USBDevice(this))
{
    setupUI();
    setupConnections();
    refreshDevices();
    
    setWindowTitle("USB Protocol Analyzer");
    resize(1200, 800);
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    topLayout = new QHBoxLayout();
    mainLayout->addLayout(topLayout);
    
    // 左侧设备列表
    leftLayout = new QVBoxLayout();
    topLayout->addLayout(leftLayout, 1);
    
    deviceGroup = new QGroupBox("USB Devices", this);
    leftLayout->addWidget(deviceGroup);
    
    QVBoxLayout *deviceLayout = new QVBoxLayout(deviceGroup);
    deviceList = new QListWidget(this);
    deviceLayout->addWidget(deviceList);
    
    refreshButton = new QPushButton("Refresh Devices", this);
    deviceLayout->addWidget(refreshButton);
    
    // 控制按钮组
    controlGroup = new QGroupBox("Control", this);
    leftLayout->addWidget(controlGroup);
    
    QVBoxLayout *controlLayout = new QVBoxLayout(controlGroup);
    startButton = new QPushButton("Start Capture", this);
    stopButton = new QPushButton("Stop Capture", this);
    clearButton = new QPushButton("Clear Log", this);
    
    controlLayout->addWidget(startButton);
    controlLayout->addWidget(stopButton);
    controlLayout->addWidget(clearButton);
    
    stopButton->setEnabled(false);
    
    // 右侧数据区域
    rightLayout = new QVBoxLayout();
    topLayout->addLayout(rightLayout, 2);
    
    // 日志区域
    logGroup = new QGroupBox("Log", this);
    rightLayout->addWidget(logGroup, 1);
    
    QVBoxLayout *logLayout = new QVBoxLayout(logGroup);
    logText = new QTextEdit(this);
    logText->setReadOnly(true);
    logLayout->addWidget(logText);
    
    // 数据区域
    dataGroup = new QGroupBox("Captured Data", this);
    rightLayout->addWidget(dataGroup, 2);
    
    QVBoxLayout *dataLayout = new QVBoxLayout(dataGroup);
    dataText = new QTextEdit(this);
    dataText->setReadOnly(true);
    dataLayout->addWidget(dataText);
}

void MainWindow::setupConnections()
{
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshDevices);
    connect(startButton, &QPushButton::clicked, this, &MainWindow::startCapture);
    connect(stopButton, &QPushButton::clicked, this, &MainWindow::stopCapture);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::clearLog);
    connect(usbDevice, &USBDevice::dataReceived, this, &MainWindow::onDeviceDataReceived);
}

void MainWindow::refreshDevices()
{
    deviceList->clear();
    auto devices = usbDevice->getDeviceList();
    
    for (const auto &device : devices) {
        QString itemText = QString("VID: %1 PID: %2 - %3")
                              .arg(device.vendorId, 4, 16, QChar('0'))
                              .arg(device.productId, 4, 16, QChar('0'))
                              .arg(device.description);
        deviceList->addItem(itemText);
    }
    
    logText->append(QString("[%1] Found %2 USB devices")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                    .arg(devices.size()));
}

void MainWindow::startCapture()
{
    if (deviceList->currentRow() < 0) {
        QMessageBox::warning(this, "Warning", "Please select a USB device first!");
        return;
    }
    
    if (usbDevice->startCapture(deviceList->currentRow())) {
        startButton->setEnabled(false);
        stopButton->setEnabled(true);
        logText->append(QString("[%1] Started capturing USB data")
                        .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
    } else {
        QMessageBox::critical(this, "Error", "Failed to start USB capture!");
    }
}

void MainWindow::stopCapture()
{
    usbDevice->stopCapture();
    startButton->setEnabled(true);
    stopButton->setEnabled(false);
    logText->append(QString("[%1] Stopped capturing USB data")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
}

void MainWindow::clearLog()
{
    logText->clear();
    dataText->clear();
}

void MainWindow::onDeviceDataReceived(const QByteArray &data)
{
    QString hexData;
    for (int i = 0; i < data.size(); ++i) {
        hexData += QString("%1 ").arg((quint8)data[i], 2, 16, QChar('0')).toUpper();
        if ((i + 1) % 16 == 0) hexData += "\n";
    }
    
    dataText->append(QString("[%1] Received %2 bytes:\n%3")
                     .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                     .arg(data.size())
                     .arg(hexData));
}