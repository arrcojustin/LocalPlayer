// localplayer.h
#ifndef LOCALPLAYER_H
#define LOCALPLAYER_H

#include <QMainWindow>
#include <QProcess>

QT_BEGIN_NAMESPACE
namespace Ui { class LocalPlayer; }
QT_END_NAMESPACE

class FFmpegThread;
class VideoWindow;

class LocalPlayer : public QMainWindow
{
    Q_OBJECT

public:
    LocalPlayer(QWidget *parent = nullptr);
    ~LocalPlayer();

private slots:
    void on_actionServer_IP_triggered();
    void on_actionConfigurePort_triggered();
    void on_actionConfigureAppName_triggered();
    void on_actionConfigureStreamKey_triggered();
    void on_actionStartStream_triggered();
    void on_actionStopStream_triggered();

    // 新增的音频控制槽函数
    void on_actionSoundOpen_triggered();
    void on_actionSoundClose_triggered();

private:
    Ui::LocalPlayer *ui;
    QString m_ipAddress;
    int m_port;
    QString m_appName;
    QString m_streamKey;
    FFmpegThread* m_ffmpegThread;
    VideoWindow* m_videoWindow;
    QProcess* m_ffmpegServerProcess;
    QProcess* m_ffmpegPlayerProcess;

    // 新增的音频状态变量
    bool m_isSoundEnabled;
};
#endif // LOCALPLAYER_H
