#ifndef FFMPEGTHREAD_H
#define FFMPEGTHREAD_H

#include <QThread>
#include <QMutex>
#include <QImage>
#include <QProcess>

class FFmpegThread : public QThread
{
    Q_OBJECT

public:
    explicit FFmpegThread(QObject *parent = nullptr);
    ~FFmpegThread();

    void setProcess(QProcess* process);
    void stop();

protected:
    void run() override;

signals:
    void frameReady(const QImage& frame);
    void resolutionReady(int width, int height); // 新增信号，用于传递分辨率

private:
    QProcess* m_ffmpegProcess;
    QMutex m_mutex;
    bool m_stopped;
};

#endif // FFMPEGTHREAD_H
