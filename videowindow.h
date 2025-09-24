#ifndef VIDEOWINDOW_H
#define VIDEOWINDOW_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QImage>

class VideoWindow : public QWidget
{
    Q_OBJECT

public:
    explicit VideoWindow(QWidget *parent = nullptr);
    ~VideoWindow();

public slots:
    void updateFrame(const QImage& frame);
    void setResolution(int width, int height); // 新增槽函数，用于设置分辨率

private slots:
    void toggleFullScreen(); // 新增槽函数，用于全屏切换

protected:
    void keyPressEvent(QKeyEvent *event) override; // 处理键盘事件

private:
    QLabel* m_videoLabel;
    bool m_isFullScreen;
    QRect m_originalGeometry;
};

#endif // VIDEOWINDOW_H
