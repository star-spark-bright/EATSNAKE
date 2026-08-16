#pragma once

#include <QWidget>

#include "snakegame.h"

namespace EatSnake {

// Draws game state and forwards arrow-key input without owning game rules.
class GameBoard final : public QWidget {
    Q_OBJECT

public:
    explicit GameBoard(SnakeGame* game, QWidget* parent = nullptr);

signals:
    void directionRequested(Direction direction);
    void pauseToggleRequested();

protected:
    void paintEvent(QPaintEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;

private:
    SnakeGame* m_game;
};

} // namespace EatSnake
