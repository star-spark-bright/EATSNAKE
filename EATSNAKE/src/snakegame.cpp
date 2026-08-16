#include "snakegame.h"

#include <QRandomGenerator>

namespace EatSnake {

SnakeGame::SnakeGame(QObject* parent)
    : QObject(parent) {
    m_timer.setInterval(kTickIntervalMs);
    connect(&m_timer, &QTimer::timeout, this, &SnakeGame::advance);
}

void SnakeGame::startNewGame() {
    resetSnakeToStart();
    m_score = 0;
    m_magnetTicks = 0;
    m_shieldCharges = 0;
    m_paused = false;
    m_running = true;
    placeFood();
    placePowerUp();
    m_timer.start();
    emit scoreChanged(m_score);
    emit skillsChanged(m_magnetTicks, m_shieldCharges);
    emit pausedChanged(false);
    emit boardChanged();
}

void SnakeGame::stopGame() {
    if (!m_running) {
        return;
    }
    m_timer.stop();
    m_running = false;
    m_paused = false;
    emit pausedChanged(false);
    emit boardChanged();
}

void SnakeGame::setPaused(bool paused) {
    if (!m_running || m_paused == paused) {
        return;
    }
    m_paused = paused;
    paused ? m_timer.stop() : m_timer.start();
    emit pausedChanged(m_paused);
    emit boardChanged();
}

void SnakeGame::changeDirection(Direction direction) {
    if (!m_running || m_paused || m_pendingDirection != m_direction) {
        return;
    }
    const bool reversing = (m_direction == Direction::Up && direction == Direction::Down)
                           || (m_direction == Direction::Down && direction == Direction::Up)
                           || (m_direction == Direction::Left && direction == Direction::Right)
                           || (m_direction == Direction::Right && direction == Direction::Left);
    if (!reversing) {
        m_pendingDirection = direction;
    }
}

const QList<QPoint>& SnakeGame::snake() const { return m_snake; }
QPoint SnakeGame::food() const { return m_food; }
QPoint SnakeGame::powerUp() const { return m_powerUp; }
PowerUp SnakeGame::powerUpType() const { return m_powerUpType; }
int SnakeGame::score() const { return m_score; }
int SnakeGame::columns() const { return kColumns; }
int SnakeGame::rows() const { return kRows; }
int SnakeGame::magnetTicks() const { return m_magnetTicks; }
int SnakeGame::shieldCharges() const { return m_shieldCharges; }
bool SnakeGame::isPaused() const { return m_paused; }
bool SnakeGame::isRunning() const { return m_running; }

void SnakeGame::advance() {
    m_direction = m_pendingDirection;
    const QPoint head = nextHead();
    const bool growing = head == m_food || foodIsInMagnetRange(head);
    if (hitsWall(head) || hitsSnake(head, growing)) {
        if (m_shieldCharges > 0) {
            --m_shieldCharges;
            resetSnakeToStart();
            if (m_snake.contains(m_food)) {
                placeFood();
            }
            if (m_snake.contains(m_powerUp)) {
                placePowerUp();
            }
            emit skillsChanged(m_magnetTicks, m_shieldCharges);
            emit boardChanged();
            return;
        }
        m_timer.stop();
        m_running = false;
        emit boardChanged();
        emit gameOver(m_score);
        return;
    }

    m_snake.prepend(head);
    if (growing) {
        m_score += 10;
        placeFood();
        if (m_powerUp.x() < 0) {
            placePowerUp();
        }
        emit scoreChanged(m_score);
    } else {
        m_snake.removeLast();
    }

    if (head == m_powerUp) {
        activatePowerUp();
    }
    if (m_magnetTicks > 0) {
        --m_magnetTicks;
        emit skillsChanged(m_magnetTicks, m_shieldCharges);
    }
    emit boardChanged();
}

QPoint SnakeGame::nextHead() const {
    QPoint movement;
    switch (m_direction) {
    case Direction::Up: movement = QPoint(0, -1); break;
    case Direction::Down: movement = QPoint(0, 1); break;
    case Direction::Left: movement = QPoint(-1, 0); break;
    case Direction::Right: movement = QPoint(1, 0); break;
    }
    return m_snake.first() + movement;
}

bool SnakeGame::hitsWall(const QPoint& position) const {
    return position.x() < 0 || position.x() >= kColumns || position.y() < 0 || position.y() >= kRows;
}

bool SnakeGame::hitsSnake(const QPoint& position, bool growing) const {
    const int occupiedCells = m_snake.size() - (growing ? 0 : 1);
    for (int index = 0; index < occupiedCells; ++index) {
        if (m_snake.at(index) == position) {
            return true;
        }
    }
    return false;
}

bool SnakeGame::foodIsInMagnetRange(const QPoint& head) const {
    return m_magnetTicks > 0 && qAbs(head.x() - m_food.x()) <= 4 && qAbs(head.y() - m_food.y()) <= 4;
}

void SnakeGame::resetSnakeToStart() {
    m_snake = {QPoint(8, 12), QPoint(7, 12), QPoint(6, 12)};
    m_direction = Direction::Right;
    m_pendingDirection = Direction::Right;
}

void SnakeGame::placeFood() {
    do {
        m_food = QPoint(QRandomGenerator::global()->bounded(kColumns),
                         QRandomGenerator::global()->bounded(kRows));
    } while (m_snake.contains(m_food) || m_food == m_powerUp);
}

void SnakeGame::placePowerUp() {
    do {
        m_powerUp = QPoint(QRandomGenerator::global()->bounded(kColumns),
                           QRandomGenerator::global()->bounded(kRows));
    } while (m_snake.contains(m_powerUp) || m_powerUp == m_food);
    m_powerUpType = QRandomGenerator::global()->bounded(2) == 0 ? PowerUp::Magnet : PowerUp::Shield;
}

void SnakeGame::activatePowerUp() {
    if (m_powerUpType == PowerUp::Magnet) {
        m_magnetTicks = kMagnetDurationTicks;
    } else {
        ++m_shieldCharges;
    }
    m_powerUp = QPoint(-1, -1);
    emit skillsChanged(m_magnetTicks, m_shieldCharges);
}

} // namespace EatSnake
