#include "localplayer.h"
#include "ui_localplayer.h"
#include "ffmpegthread.h"
#include "videowindow.h"
#include <QInputDialog>
#include <QMessageBox>
#include <QDebug>
#include <QProcess>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QThread>

LocalPlayer::LocalPlayer(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LocalPlayer)
    , m_ipAddress("0.0.0.0")
    , m_port(1935)
    , m_appName("live")
    , m_streamKey("stream")
    , m_ffmpegThread(new FFmpegThread(this))
    , m_videoWindow(new VideoWindow(nullptr))
    , m_ffmpegServerProcess(nullptr)
    , m_ffmpegPlayerProcess(nullptr)
    , m_isSoundEnabled(true) // 初始化音频开关
{
    ui->setupUi(this);

    connect(ui->actionServer_IP, &QAction::triggered, this, &LocalPlayer::on_actionServer_IP_triggered);
    connect(ui->actionStartStream, &QAction::triggered, this, &LocalPlayer::on_actionStartStream_triggered);
    connect(ui->actionStopStream, &QAction::triggered, this, &LocalPlayer::on_actionStopStream_triggered);
    connect(ui->actionConfigurePort, &QAction::triggered, this, &LocalPlayer::on_actionConfigurePort_triggered);
    connect(ui->actionConfigureAppName, &QAction::triggered, this, &LocalPlayer::on_actionConfigureAppName_triggered);
    connect(ui->actionConfigureStreamKey, &QAction::triggered, this, &LocalPlayer::on_actionConfigureStreamKey_triggered);

    // 连接新加的音频控制动作
    connect(ui->actionSoundOpen, &QAction::triggered, this, &LocalPlayer::on_actionSoundOpen_triggered);
    connect(ui->actionSoundClose, &QAction::triggered, this, &LocalPlayer::on_actionSoundClose_triggered);

    connect(m_ffmpegThread, &FFmpegThread::frameReady, m_videoWindow, &VideoWindow::updateFrame);
    connect(m_ffmpegThread, &FFmpegThread::resolutionReady, m_videoWindow, &VideoWindow::setResolution);

    this->hide();
    m_videoWindow->show();
}

LocalPlayer::~LocalPlayer()
{
    on_actionStopStream_triggered();
    delete ui;
    if (m_ffmpegThread) {
        delete m_ffmpegThread;
    }
    if (m_videoWindow) {
        delete m_videoWindow;
    }
}

void LocalPlayer::on_actionServer_IP_triggered()
{
    bool ok;
    QString newIp = QInputDialog::getText(this, tr("配置服务器 IP"),
                                          tr("请输入服务器 IP (例如: 0.0.0.0):"), QLineEdit::Normal,
                                          m_ipAddress, &ok);
    if (ok && !newIp.isEmpty()) {
        m_ipAddress = newIp;
        QMessageBox::information(this, tr("成功"), tr("IP地址已保存: ") + m_ipAddress);
    }
}

void LocalPlayer::on_actionConfigurePort_triggered()
{
    bool ok;
    int newPort = QInputDialog::getInt(this, tr("配置端口"),
                                       tr("请输入端口号:"), m_port, 1, 65535, 1, &ok);
    if (ok) {
        m_port = newPort;
        QMessageBox::information(this, tr("成功"), tr("端口号已保存: ") + QString::number(m_port));
    }
}

void LocalPlayer::on_actionConfigureAppName_triggered()
{
    bool ok;
    QString newAppName = QInputDialog::getText(this, tr("配置应用名"),
                                               tr("请输入应用名/后缀 (例如: live):"), QLineEdit::Normal,
                                               m_appName, &ok);
    if (ok) {
        m_appName = newAppName;
        QMessageBox::information(this, tr("成功"), tr("应用名已保存: ") + m_appName);
    }
}

void LocalPlayer::on_actionConfigureStreamKey_triggered()
{
    bool ok;
    QString newStreamKey = QInputDialog::getText(this, tr("配置推流码"),
                                                 tr("请输入推流码 (可选):"), QLineEdit::Normal,
                                                 m_streamKey, &ok);
    if (ok) {
        m_streamKey = newStreamKey;
        QMessageBox::information(this, tr("成功"), tr("推流码已保存: ") + newStreamKey);
    }
}

void LocalPlayer::on_actionStartStream_triggered()
{
    if (m_ffmpegServerProcess && m_ffmpegServerProcess->state() == QProcess::Running) {
        QMessageBox::warning(this, tr("警告"), tr("服务已在运行中。"));
        return;
    }

    QString ffmpegPath = QCoreApplication::applicationDirPath() + "/ffmpeg/bin/ffmpeg.exe";

    if (!QFile::exists(ffmpegPath)) {
        QMessageBox::critical(this, tr("错误"), tr("找不到 FFmpeg 可执行文件。请确保路径正确。") + "\n" + ffmpegPath);
        return;
    }

    // 完整的 FFmpeg 命令，实现 RTMP 监听和解码
    QString serverUrl = QString("rtmp://%1:%2/%3/%4").arg(m_ipAddress).arg(m_port).arg(m_appName).arg(m_streamKey);
    QStringList serverArgs;
    serverArgs << "-listen" << "1"
               << "-i" << serverUrl;

    // 根据 m_isSoundEnabled 动态添加音频控制参数
    if (!m_isSoundEnabled) {
        serverArgs << "-an"; // 不接收音频
    }

    serverArgs << "-sn"
               << "-c:v" << "rawvideo"
               << "-pix_fmt" << "bgra"
               << "-f" << "rawvideo"
               << "-report"
               << "pipe:1"; // 将解码后的裸数据输出到标准输出

    qDebug() << "Launching FFmpeg Process:" << ffmpegPath << serverArgs;

    m_ffmpegServerProcess = new QProcess(this);
    m_ffmpegServerProcess->setProcessChannelMode(QProcess::MergedChannels); // 捕获所有输出
    m_ffmpegServerProcess->start(ffmpegPath, serverArgs);

    // 已经移除了 FFmpeg 的日志信号连接

    if (!m_ffmpegServerProcess->waitForStarted(5000)) {
        QMessageBox::critical(this, tr("错误"), tr("无法启动 FFmpeg 进程。") + "\n" + m_ffmpegServerProcess->errorString());
        on_actionStopStream_triggered();
        return;
    }

    m_ffmpegThread->setProcess(m_ffmpegServerProcess);
    m_ffmpegThread->start();

    QMessageBox::information(this, tr("服务启动"), tr("RTMP服务器已启动，等待 OBS 推流到 ") + serverUrl);
}

void LocalPlayer::on_actionStopStream_triggered()
{
    if (m_ffmpegThread && m_ffmpegThread->isRunning()) {
        m_ffmpegThread->stop();
        m_ffmpegThread->wait();
    }

    if (m_ffmpegServerProcess) {
        m_ffmpegServerProcess->kill();
        m_ffmpegServerProcess->waitForFinished();
        delete m_ffmpegServerProcess;
        m_ffmpegServerProcess = nullptr;
    }

    if (m_ffmpegPlayerProcess) {
        m_ffmpegPlayerProcess->kill();
        m_ffmpegPlayerProcess->waitForFinished();
        delete m_ffmpegPlayerProcess;
        m_ffmpegPlayerProcess = nullptr;
    }

    m_videoWindow->hide();
    QMessageBox::information(this, tr("服务停止"), tr("服务已停止。"));
}

// 新增的槽函数实现
void LocalPlayer::on_actionSoundOpen_triggered()
{
    m_isSoundEnabled = true;
    QMessageBox::information(this, tr("成功"), tr("已设置为接收音频。请重新启动推流服务以生效。"));
}

void LocalPlayer::on_actionSoundClose_triggered()
{
    m_isSoundEnabled = false;
    QMessageBox::information(this, tr("成功"), tr("已设置为不接收音频。请重新启动推流服务以生效。"));
}
