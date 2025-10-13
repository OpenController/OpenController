#include "HidManager.h"
#include <hidapi.h>
#include <QDebug>

HidManager::HidManager(QObject *parent) : QObject(parent)
{
    if (hid_init()) {
        qCritical() << "Failed to initialize hidapi";
    }
}

HidManager::~HidManager()
{
    hid_exit();
}

void HidManager::startDeviceScan()
{
    m_stopped = false;
    QList<DeviceInfo> deviceList;
    hid_device_info *devs, *cur_dev;

    qDebug() << "--- Starting Device Scan ---";

    devs = hid_enumerate(0x0, 0x0);
    cur_dev = devs;
    while (cur_dev) {
        qDebug() << "Found Device:"
                 << QString::fromWCharArray(cur_dev->product_string)
                 << "VID:" << QString::number(cur_dev->vendor_id, 16)
                 << "PID:" << QString::number(cur_dev->product_id, 16)
                 << "Usage Page:" << QString::number(cur_dev->usage_page, 16)
                 << "Usage:" << QString::number(cur_dev->usage, 16);

        bool isAGamepad = (cur_dev->usage_page == 0x01) &&
                          (cur_dev->usage == 0x05 || cur_dev->usage == 0x04);

        if (isAGamepad) {
            qDebug() << "==> This is a Gamepad/Joystick. Adding to list.";
            if (!m_stopped) {
                DeviceInfo info;
                info.path = QString::fromUtf8(cur_dev->path);
                info.vendorId = cur_dev->vendor_id;
                info.productId = cur_dev->product_id;
                info.manufacturer = QString::fromWCharArray(cur_dev->manufacturer_string);
                info.product = QString::fromWCharArray(cur_dev->product_string);
                deviceList.append(info);
            }
        }

        cur_dev = cur_dev->next;
    }
    hid_free_enumeration(devs);

    qDebug() << "--- Device Scan Finished ---";

    if (!m_stopped) {
        emit deviceListReady(deviceList);
    }
    emit finished();
}

void HidManager::startListening(const QString &path)
{
    m_stopped = false;
    m_selectedDevicePath = path;
    listenLoop();
    emit finished();
}

void HidManager::stop()
{
    m_stopped = true;
}

void HidManager::listenLoop()
{
    if (m_selectedDevicePath.isEmpty()) {
        qWarning() << "No device path selected for listening.";
        return;
    }

    hid_device* handle = hid_open_path(m_selectedDevicePath.toUtf8().constData());

    if (!handle) {
        qCritical() << "Unable to open device:" << m_selectedDevicePath;
        qCritical() << "HID Error:" << QString::fromWCharArray(hid_error(nullptr));
        return;
    }

    qDebug() << "Successfully opened device. Start reading...";

    unsigned char buf[256];

    while (!m_stopped) {
        int res = hid_read_timeout(handle, buf, sizeof(buf), 50);

        if (res > 0) {
            QByteArray data((const char*)buf, res);
            emit reportReceived(data);
        } else if (res < 0) {
            qCritical() << "HID read error:" << QString::fromWCharArray(hid_error(handle));
            m_stopped = true;
        }
    }

    hid_close(handle);
    qDebug() << "Stopped listening and closed device.";
}