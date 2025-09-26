#include "drawingwidget.h"
#include <QPainter>
#include <QMouseEvent>

DrawingWidget::DrawingWidget(QWidget *parent) : QWidget(parent) {
    pixmap = QPixmap(1000, 700);
    pixmap.fill(Qt::white);
    setFixedSize(1000, 700);
    setFocusPolicy(Qt::StrongFocus);
}

void DrawingWidget::setColor(QColor c) {
    color = c;
}

void DrawingWidget::setEraser(bool e) {
    eraser = e;
}

QPixmap DrawingWidget::getPixmap() const {
    return pixmap;
}

void DrawingWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.drawPixmap(0, 0, pixmap);
}

void DrawingWidget::drawFromFriend(const QColor &color, const QPoint &pos) {
    if( Qt::LeftButton) {
        QPainter p(&pixmap);
        p.setBrush(color);
        p.setPen(Qt::NoPen);
        p.drawEllipse(pos, 6, 6);
        update();
    }
}

void DrawingWidget::mouseMoveEvent(QMouseEvent *event) {
    if (event->buttons() & Qt::LeftButton) {
        QPainter p(&pixmap);
        p.setBrush(eraser ? Qt::white : color);
        p.setPen(Qt::NoPen);
        p.drawEllipse(event->pos(), 6, 6);
        update();
        emit mouseMoveSignal( eraser ? Qt::white : color, event->pos() );
    }
}

void DrawingWidget::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_1: setColor(Qt::red); break;
    case Qt::Key_2: setColor(Qt::green); break;
    case Qt::Key_3: setColor(Qt::blue); break;
    case Qt::Key_4: setColor(Qt::black); break;
    case Qt::Key_5: setColor(Qt::yellow); break;
    default: QWidget::keyPressEvent(event); break;
    }
}
