#include "ffmpegthread.h"
#include <QDebug>
#include <QImage>
#include <QMutexLocker>
#include <QRegularExpression>
#include <QElapsedTimer>

FFmpegThread::FFmpegThread(QObject *parent)
    : QThread(parent)
    , m_ffmpegProcess(nullptr)
    , m_stopped(false)
{
}

FFmpegThread::~FFmpegThread()
{
    stop();
    wait();
}

void FFmpegThread::setProcess(QProcess* process)
{
    m_ffmpegProcess = process;
}

void FFmpegThread::stop()
{
    QMutexLocker locker(&m_mutex);
    m_stopped = true;
}

void FFmpegThread::run()
{
    if (!m_ffmpegProcess) {
        qDebug() << "FFmpeg process is not set. Exiting thread.";
        return;
    }

    qDebug() << "FFmpegThread started. Waiting for video data...";

    int frameWidth = 0;
    int frameHeight = 0;

    QByteArray buffer;

    // 持续读取数据直到找到分辨率信息
    while (m_ffmpegProcess->state() == QProcess::Running && (frameWidth == 0 || frameHeight == 0)) {
        m_ffmpegProcess->waitForReadyRead(100);
        buffer.append(m_ffmpegProcess->readAll());

        QRegularExpression regex("Stream #0:0.*?Video:.*?, ([0-9]+)x([0-9]+)");
        QRegularExpressionMatch match = regex.match(QString::fromLocal8Bit(buffer));

        if (match.hasMatch()) {
            frameWidth = match.captured(1).toInt();
            frameHeight = match.captured(2).toInt();
            qDebug() << "Detected video resolution:" << frameWidth << "x" << frameHeight;
            emit resolutionReady(frameWidth, frameHeight);

            // 移除已解析的日志部分，只保留视频数据
            int logEndIndex = buffer.indexOf(match.captured(0).toLocal8Bit()) + match.captured(0).size();
            buffer.remove(0, logEndIndex);

            break;
        }

        QMutexLocker locker(&m_mutex);
        if (m_stopped) {
            return;
        }
    }

    if (frameWidth == 0 || frameHeight == 0) {
        qDebug() << "Could not detect video resolution. Exiting thread.";
        return;
    }

    int bytesPerFrame = frameWidth * frameHeight * 4;

    while (true) {
        {
            QMutexLocker locker(&m_mutex);
            if (m_stopped) {
                break;
            }
        }

        if (m_ffmpegProcess->state() != QProcess::Running) {
            qDebug() << "FFmpeg process has finished. Exiting thread.";
            break;
        }

        // 持续读取数据并添加到缓冲区
        buffer.append(m_ffmpegProcess->readAll());

        // 如果缓冲区有足够的数据，就处理一帧
        if (buffer.size() >= bytesPerFrame) {
            QByteArray frameData = buffer.left(bytesPerFrame);
            buffer.remove(0, bytesPerFrame);

            QImage image((const uchar*)frameData.data(), frameWidth, frameHeight, QImage::Format_RGB32);
            if (!image.isNull()) {
                emit frameReady(image.copy());
            }
        } else {
            // 如果数据不足，等待一小段时间
            m_ffmpegProcess->waitForReadyRead(10);
        }
    }
    qDebug() << "FFmpegThread stopped.";
}
