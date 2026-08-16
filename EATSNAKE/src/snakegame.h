#pragma once

#include <QList>
#include <QObject>
#include <QPoint>
#include <QTimer>

namespace EatSnake {

enum class Direction { Up, Down, Left, Right };
enum class PowerUp { Magnet, Shield };

// Owns the snake rules, timed movement, and collectible skill effects.
class SnakeGame final : public QObject {
    Q_OBJECT

public:
    explicit SnakeGame(QObject* parent = nullptr);

    void startNewGame();
    void stopGame();
    void setPaused(bool paused);
    void changeDirection(Direction direction);

    [[nodiscard]] const QList<QPoint>& snake() const;
    [[nodiscard]] QPoint food() const;
    [[nodiscard]] QPoint powerUp() const;
    [[nodiscard]] PowerUp powerUpType() const;
    [[nodiscard]] int score() const;
    [[nodiscard]] int columns() const;
    [[nodiscard]] int rows() const;
    [[nodiscard]] int magnetTicks() const;
    [[nodiscard]] int shieldCharges() const;
    [[nodiscard]] bool isPaused() const;
    [[nodiscard]] bool isRunning() const;

signals:
    void boardChanged();
    void scoreChanged(int score);
    void pausedChanged(bool paused);
    void skillsChanged(int magnetTicks, int shieldCharges);
    void gameOver(int finalScore);

private slots:
    void advance();

private:
    [[nodiscard]] QPoint nextHead() const;
    [[nodiscard]] bool hitsWall(const QPoint& position) const;
    [[nodiscard]] bool hitsSnake(const QPoint& position, bool growing) const;
    [[nodiscard]] bool foodIsInMagnetRange(const QPoint& head) const;
    void resetSnakeToStart();
    void placeFood();
    void placePowerUp();
    void activatePowerUp();

    static constexpr int kColumns = 28;
    static constexpr int kRows = 24;
    static constexpr int kTickIntervalMs = 130;
    static constexpr int kMagnetDurationTicks = 100;

    QList<QPoint> m_snake;
    QPoint m_food;
    QPoint m_powerUp = QPoint(-1, -1);
    PowerUp m_powerUpType = PowerUp::Magnet;
    Direction m_direction = Direction::Right;
    Direction m_pendingDirection = Direction::Right;
    QTimer m_timer;
    int m_score = 0;
    int m_magnetTicks = 0;
    int m_shieldCharges = 0;
    bool m_paused = false;
    bool m_running = false;
};

} // namespace EatSnake
