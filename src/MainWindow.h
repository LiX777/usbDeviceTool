#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QComboBox>
#include "USBDevice.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void refreshDevices();
    void startCapture();
    void stopCapture();
    void clearLog();
    void onDeviceDataReceived(const QByteArray &data);

private:
    void setupUI();
    void setupConnections();

    // UI组件
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QHBoxLayout *topLayout;
    QVBoxLayout *leftLayout;
    QVBoxLayout *rightLayout;
    
    QGroupBox *deviceGroup;
    QListWidget *deviceList;
    QPushButton *refreshButton;
    
    QGroupBox *controlGroup;
    QPushButton *startButton;
    QPushButton *stopButton;
    QPushButton *clearButton;
    
    QGroupBox *logGroup;
    QTextEdit *logText;
    
    QGroupBox *dataGroup;
    QTextEdit *dataText;
    
    // USB设备
    USBDevice *usbDevice;
};

#endif // MAINWINDOW_H