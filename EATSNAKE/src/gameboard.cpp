#include "gameboard.h"

#include <QFont>
#include <QKeyEvent>
#include <QPainter>
#include <QPen>
#include <QPolygonF>

namespace EatSnake {

GameBoard::GameBoard(SnakeGame* game, QWidget* parent)
    : QWidget(parent), m_game(game) {
    setFocusPolicy(Qt::StrongFocus);
    setMinimumSize(560, 480);
}

void GameBoard::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor("#1f2933"));

    const qreal cellSize = qMin(static_cast<qreal>(width()) / m_game->columns(),
                                static_cast<qreal>(height()) / m_game->rows());
    const QSizeF gridSize(cellSize * m_game->columns(), cellSize * m_game->rows());
    const QPointF gridOrigin((width() - gridSize.width()) / 2.0,
                             (height() - gridSize.height()) / 2.0);
    const QRectF gridRect(gridOrigin, gridSize);
    const auto toRect = [cellSize, gridOrigin](const QPoint& cell) {
        return QRectF(gridOrigin.x() + cell.x() * cellSize + 1.5,
                      gridOrigin.y() + cell.y() * cellSize + 1.5,
                      cellSize - 3.0, cellSize - 3.0);
    };

    painter.setPen(QPen(QColor("#344554"), 1));
    for (int column = 0; column <= m_game->columns(); ++column) {
        const qreal x = gridOrigin.x() + column * cellSize;
        painter.drawLine(QPointF(x, gridRect.top()), QPointF(x, gridRect.bottom()));
    }
    for (int row = 0; row <= m_game->rows(); ++row) {
        const qreal y = gridOrigin.y() + row * cellSize;
        painter.drawLine(QPointF(gridRect.left(), y), QPointF(gridRect.right(), y));
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#ef5350"));
    painter.drawEllipse(toRect(m_game->food()));

    const QPoint powerUp = m_game->powerUp();
    if (powerUp.x() >= 0) {
        const QRectF powerRect = toRect(powerUp).adjusted(2.0, 2.0, -2.0, -2.0);
        if (m_game->powerUpType() == PowerUp::Magnet) {
            painter.setBrush(QColor("#2196f3"));
            painter.drawEllipse(powerRect);
            painter.setPen(QPen(Qt::white, 1.8));
            const QPointF center = powerRect.center();
            painter.drawLine(QPointF(center.x() - powerRect.width() * 0.20, center.y() - powerRect.height() * 0.20),
                             QPointF(center.x() - powerRect.width() * 0.20, center.y() + powerRect.height() * 0.20));
            painter.drawLine(QPointF(center.x() + powerRect.width() * 0.20, center.y() - powerRect.height() * 0.20),
                             QPointF(center.x() + powerRect.width() * 0.20, center.y() + powerRect.height() * 0.20));
            painter.drawLine(QPointF(center.x() - powerRect.width() * 0.20, center.y() + powerRect.height() * 0.20),
                             QPointF(center.x() + powerRect.width() * 0.20, center.y() + powerRect.height() * 0.20));
        } else {
            painter.setBrush(QColor("#ffc107"));
            const QPointF center = powerRect.center();
            const QPolygonF shield {{center.x(), powerRect.top()}, {powerRect.right(), center.y() - 2.0},
                                    {center.x(), powerRect.bottom()}, {powerRect.left(), center.y() - 2.0}};
            painter.drawPolygon(shield);
            painter.setPen(QPen(QColor("#fff8e1"), 1.3));
            painter.drawLine(QPointF(center.x(), powerRect.top() + powerRect.height() * 0.24),
                             QPointF(center.x(), powerRect.bottom() - powerRect.height() * 0.24));
        }
    }

    painter.setPen(Qt::NoPen);
    const QList<QPoint>& snake = m_game->snake();
    for (int index = snake.size() - 1; index >= 0; --index) {
        painter.setBrush(index == 0 ? QColor("#8bc34a") : QColor("#4caf50"));
        painter.drawRoundedRect(toRect(snake.at(index)), 5.0, 5.0);
    }

    if (m_game->isPaused() || !m_game->isRunning()) {
        painter.fillRect(rect(), QColor(0, 0, 0, 105));
        painter.setPen(Qt::white);
        painter.setFont(QFont("Microsoft YaHei", 20, QFont::Bold));
        painter.drawText(rect(), Qt::AlignCenter,
                         m_game->isPaused() ? tr("已暂停") : tr("游戏已停止"));
    }
}

void GameBoard::keyPressEvent(QKeyEvent* event) {
    switch (event->key()) {
    case Qt::Key_Up: emit directionRequested(Direction::Up); break;
    case Qt::Key_Down: emit directionRequested(Direction::Down); break;
    case Qt::Key_Left: emit directionRequested(Direction::Left); break;
    case Qt::Key_Right: emit directionRequested(Direction::Right); break;
    case Qt::Key_Space: emit pauseToggleRequested(); break;
    default: QWidget::keyPressEvent(event); return;
    }
    event->accept();
}

} // namespace EatSnake
