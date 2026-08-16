#pragma once

#include <QMainWindow>

class QLabel;
class QPushButton;

namespace EatSnake {

class GameBoard;
class SnakeGame;

// Coordinates sidebar controls and game presentation.
class MainWindow final : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void updateScore(int score);
    void updateSkills(int magnetTicks, int shieldCharges);
    void updatePauseButton(bool paused);
    void showGameOver(int score);

private:
    SnakeGame* m_game;
    GameBoard* m_board;
    QLabel* m_scoreValue;
    QLabel* m_statusValue;
    QLabel* m_skillValue;
};

} // namespace EatSnake
