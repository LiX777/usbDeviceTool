#include "USBDevice.h"
#include <QDebug>
#include <QThread>

USBDevice::USBDevice(QObject *parent)
    : QObject(parent), m_ctx(nullptr), m_deviceHandle(nullptr), 
      m_isCapturing(false), m_transfer(nullptr)
{
    int ret = libusb_init(&m_ctx);
    if (ret < 0) {
        qCritical() << "Failed to initialize libusb:" << libusb_error_name(ret);
    }
}

USBDevice::~USBDevice()
{
    stopCapture();
    if (m_ctx) {
        libusb_exit(m_ctx);
    }
}

QList<USBDeviceInfo> USBDevice::getDeviceList()
{
    m_deviceList.clear();
    
    if (!m_ctx) return m_deviceList;

    libusb_device **devs;
    ssize_t cnt = libusb_get_device_list(m_ctx, &devs);
    
    if (cnt < 0) {
        qWarning() << "Failed to get USB device list";
        return m_deviceList;
    }

    for (ssize_t i = 0; i < cnt; i++) {
        libusb_device *dev = devs[i];
        libusb_device_descriptor desc;
        
        int ret = libusb_get_device_descriptor(dev, &desc);
        if (ret < 0) {
            continue;
        }

        USBDeviceInfo deviceInfo;
        deviceInfo.vendorId = desc.idVendor;
        deviceInfo.productId = desc.idProduct;
        deviceInfo.device = dev;
        
        // 获取设备描述
        libusb_device_handle *handle;
        if (libusb_open(dev, &handle) == 0) {
            unsigned char string[256];
            if (libusb_get_string_descriptor_ascii(handle, desc.iProduct, string, sizeof(string)) > 0) {
                deviceInfo.description = QString::fromLatin1(reinterpret_cast<char*>(string));
            } else {
                deviceInfo.description = "Unknown Device";
            }
            libusb_close(handle);
        } else {
            deviceInfo.description = "Unknown Device (Access Denied)";
        }
        
        m_deviceList.append(deviceInfo);
        libusb_ref_device(dev); // 增加引用计数
    }
    
    libusb_free_device_list(devs, 1);
    return m_deviceList;
}

bool USBDevice::startCapture(int deviceIndex)
{
    if (deviceIndex < 0 || deviceIndex >= m_deviceList.size()) {
        return false;
    }

    stopCapture(); // 确保之前的捕获已停止

    USBDeviceInfo deviceInfo = m_deviceList[deviceIndex];
    int ret = libusb_open(deviceInfo.device, &m_deviceHandle);
    if (ret < 0) {
        qCritical() << "Failed to open device:" << libusb_error_name(ret);
        return false;
    }

    // 声明接口（对于HID设备等）
    ret = libusb_claim_interface(m_deviceHandle, 0);
    if (ret < 0) {
        qWarning() << "Failed to claim interface, continuing anyway:" << libusb_error_name(ret);
    }

    // 设置中断传输
    m_transfer = libusb_alloc_transfer(0);
    if (!m_transfer) {
        libusb_close(m_deviceHandle);
        m_deviceHandle = nullptr;
        return false;
    }

    libusb_fill_interrupt_transfer(
        m_transfer,
        m_deviceHandle,
        0x81, // 假设端点1 IN
        m_buffer,
        sizeof(m_buffer),
        transferCallback,
        this,
        0 // 超时时间
    );

    ret = libusb_submit_transfer(m_transfer);
    if (ret < 0) {
        qCritical() << "Failed to submit transfer:" << libusb_error_name(ret);
        libusb_free_transfer(m_transfer);
        libusb_close(m_deviceHandle);
        m_deviceHandle = nullptr;
        m_transfer = nullptr;
        return false;
    }

    m_isCapturing = true;
    
    // 启动一个线程来处理USB事件（在实际应用中）
    // 这里简化处理，在实际应用中需要更复杂的事件处理机制
    
    return true;
}

void USBDevice::stopCapture()
{
    if (m_transfer) {
        libusb_cancel_transfer(m_transfer);
        // 注意：实际释放应该在回调函数中完成
    }
    
    if (m_deviceHandle) {
        libusb_release_interface(m_deviceHandle, 0);
        libusb_close(m_deviceHandle);
        m_deviceHandle = nullptr;
    }
    
    m_isCapturing = false;
}

void LIBUSB_CALL USBDevice::transferCallback(struct libusb_transfer *transfer)
{
    USBDevice *usbDevice = static_cast<USBDevice*>(transfer->user_data);
    usbDevice->processTransfer(transfer);
}

void USBDevice::processTransfer(struct libusb_transfer *transfer)
{
    if (transfer->status == LIBUSB_TRANSFER_COMPLETED) {
        QByteArray data(reinterpret_cast<char*>(transfer->buffer), transfer->actual_length);
        emit dataReceived(data);
        
        // 重新提交传输以继续接收数据
        if (m_isCapturing) {
            int ret = libusb_submit_transfer(transfer);
            if (ret < 0) {
                qCritical() << "Failed to resubmit transfer:" << libusb_error_name(ret);
                m_isCapturing = false;
            }
        }
    } else {
        qWarning() << "Transfer completed with status:" << transfer->status;
        m_isCapturing = false;
    }
}