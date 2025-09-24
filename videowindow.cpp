#include "videowindow.h"
#include <QKeyEvent>

VideoWindow::VideoWindow(QWidget *parent)
    : QWidget(parent)
    , m_isFullScreen(false)
{
    setWindowTitle("本地视频播放器");

    m_videoLabel = new QLabel(this);
    m_videoLabel->setAlignment(Qt::AlignCenter);
    m_videoLabel->setScaledContents(true);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(m_videoLabel);
    setLayout(layout);
}

VideoWindow::~VideoWindow()
{
}

void VideoWindow::updateFrame(const QImage& frame)
{
    if (!frame.isNull()) {
        m_videoLabel->setPixmap(QPixmap::fromImage(frame));
    }
}

void VideoWindow::setResolution(int width, int height)
{
    if (width > 0 && height > 0) {
        // 调整窗口大小以适应视频分辨率
        this->setFixedSize(width, height);
        // 如果你需要让窗口可以调整大小，请使用 this->setMinimumSize(width, height);
    }
}

void VideoWindow::toggleFullScreen()
{
    if (m_isFullScreen) {
        // 退出全屏
        this->showNormal();
        this->setGeometry(m_originalGeometry);
        m_isFullScreen = false;
    } else {
        // 进入全屏
        m_originalGeometry = this->geometry();
        this->showFullScreen();
        m_isFullScreen = true;
    }
}

void VideoWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_F11) {
        toggleFullScreen();
    } else {
        QWidget::keyPressEvent(event);
    }
}
