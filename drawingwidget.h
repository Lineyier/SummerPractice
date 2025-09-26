#pragma once

#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QKeyEvent>

class DrawingWidget : public QWidget {
    Q_OBJECT
public:
    DrawingWidget(QWidget *parent = nullptr);
    void setColor(QColor c);
    void setEraser(bool e);
    void drawFromFriend(const QColor &color, const QPoint &pos);
    QPixmap getPixmap() const;

protected:
    void paintEvent(QPaintEvent*) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void mouseMoveSignal(const QColor &color, const QPoint &pos);
private:
    QPixmap pixmap;
    QColor color = Qt::red;
    bool eraser = false;
};
