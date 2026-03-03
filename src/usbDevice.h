#ifndef USBDEVICE_H
#define USBDEVICE_H

#include <QObject>
#include <QList>
#include <QByteArray>

// libusb头文件
#include <libusb.h>

struct USBDeviceInfo {
    quint16 vendorId;
    quint16 productId;
    QString description;
    libusb_device *device;
};

class USBDevice : public QObject
{
    Q_OBJECT

public:
    explicit USBDevice(QObject *parent = nullptr);
    ~USBDevice();

    QList<USBDeviceInfo> getDeviceList();
    bool startCapture(int deviceIndex);
    void stopCapture();
    bool isCapturing() const { return m_isCapturing; }

signals:
    void dataReceived(const QByteArray &data);

private:
    static void LIBUSB_CALL transferCallback(struct libusb_transfer *transfer);
    void processTransfer(struct libusb_transfer *transfer);

    libusb_context *m_ctx;
    libusb_device_handle *m_deviceHandle;
    QList<USBDeviceInfo> m_deviceList;
    bool m_isCapturing;
    struct libusb_transfer *m_transfer;
    unsigned char m_buffer[64]; // USB数据缓冲区
};

#endif // USBDEVICE_H