#include "mainwindow.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include "gameboard.h"
#include "snakegame.h"

namespace EatSnake {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      m_game(new SnakeGame(this)),
      m_board(new GameBoard(m_game)),
      m_scoreValue(new QLabel("0")),
      m_statusValue(new QLabel),
      m_skillValue(new QLabel) {
    setWindowTitle(tr("贪吃蛇"));
    setFixedSize(800, 500);

    auto* centralWidget = new QWidget(this);
    auto* rootLayout = new QHBoxLayout(centralWidget);
    rootLayout->setContentsMargins(10, 10, 10, 10);
    rootLayout->setSpacing(12);
    rootLayout->addWidget(m_board, 1);

    auto* sidebar = new QFrame(centralWidget);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(208);
    auto* sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(18, 22, 18, 18);
    sidebarLayout->setSpacing(10);

    auto* title = new QLabel(tr("贪吃蛇"), sidebar);
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(title);

    auto* scoreCaption = new QLabel(tr("当前得分"), sidebar);
    scoreCaption->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(scoreCaption);
    m_scoreValue->setObjectName("score");
    m_scoreValue->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(m_scoreValue);
    m_statusValue->setObjectName("status");
    m_statusValue->setAlignment(Qt::AlignCenter);
    sidebarLayout->addWidget(m_statusValue);

    m_skillValue->setObjectName("skills");
    m_skillValue->setWordWrap(true);
    sidebarLayout->addWidget(m_skillValue);

    auto* restartButton = new QPushButton(tr("重新开始"), sidebar);
    restartButton->setObjectName("restartButton");
    sidebarLayout->addWidget(restartButton);

    auto* rules = new QLabel(tr("技能说明\n• 蓝色磁铁：吸取 9×9 范围内的食物\n• 金色护盾：抵消一次碰撞并回到起点\n\n操作\n• 方向键移动\n• 空格键暂停/继续"), sidebar);
    rules->setWordWrap(true);
    rules->setObjectName("rules");
    sidebarLayout->addWidget(rules);
    sidebarLayout->addStretch();
    setCentralWidget(centralWidget);

    setStyleSheet("QMainWindow { background: #e7edf0; }"
                  "QFrame#sidebar { background: #ffffff; border-radius: 10px; }"
                  "QLabel { color: #52606d; font-family: 'Microsoft YaHei'; }"
                  "QLabel#title { color: #263238; font-size: 22px; font-weight: bold; }"
                  "QLabel#score { color: #2e7d32; font-size: 34px; font-weight: bold; }"
                  "QLabel#status { color: #607d8b; font-size: 13px; }"
                  "QLabel#skills { background: #eef6fb; border-radius: 6px; color: #2f5d7c; padding: 8px; line-height: 1.45; }"
                  "QLabel#rules { background: #f2f7f1; border-radius: 6px; padding: 10px; line-height: 1.45; }"
                  "QPushButton { background: #607d8b; color: white; border: none; border-radius: 5px; padding: 9px; font-family: 'Microsoft YaHei'; }"
                  "QPushButton:hover { background: #546e7a; }"
                  "QPushButton#restartButton { background: #43a047; }"
                  "QPushButton#restartButton:hover { background: #388e3c; }");

    connect(m_board, &GameBoard::directionRequested, m_game, &SnakeGame::changeDirection);
    connect(m_board, &GameBoard::pauseToggleRequested, this, [this] {
        if (m_game->isRunning()) {
            m_game->setPaused(!m_game->isPaused());
        }
    });
    connect(m_game, &SnakeGame::boardChanged, m_board, QOverload<>::of(&GameBoard::update));
    connect(m_game, &SnakeGame::scoreChanged, this, &MainWindow::updateScore);
    connect(m_game, &SnakeGame::skillsChanged, this, &MainWindow::updateSkills);
    connect(m_game, &SnakeGame::pausedChanged, this, &MainWindow::updatePauseButton);
    connect(m_game, &SnakeGame::gameOver, this, &MainWindow::showGameOver);
    connect(restartButton, &QPushButton::clicked, this, [this] {
        m_game->startNewGame();
        m_statusValue->setText(tr("游戏进行中"));
        m_board->setFocus();
    });

    m_game->startNewGame();
    m_statusValue->setText(tr("游戏进行中"));
    m_board->setFocus();
}

void MainWindow::updateScore(int score) { m_scoreValue->setText(QString::number(score)); }

void MainWindow::updateSkills(int magnetTicks, int shieldCharges) {
    const int magnetSeconds = (magnetTicks + 7) / 8;
    m_skillValue->setText(tr("技能状态\n磁铁：%1 秒\n护盾：%2 次")
                              .arg(magnetSeconds)
                              .arg(shieldCharges));
}

void MainWindow::updatePauseButton(bool paused) {
    if (m_game->isRunning()) {
        m_statusValue->setText(paused ? tr("游戏已暂停") : tr("游戏进行中"));
    }
}

void MainWindow::showGameOver(int score) {
    m_statusValue->setText(tr("游戏结束，得分：%1").arg(score));
    QMessageBox gameOverDialog(this);
    gameOverDialog.setWindowTitle(tr("游戏结束"));
    gameOverDialog.setIcon(QMessageBox::Information);
    gameOverDialog.setText(tr("本局得分：%1").arg(score));
    auto* restartButton = gameOverDialog.addButton(tr("重新开始"), QMessageBox::AcceptRole);
    gameOverDialog.addButton(tr("关闭"), QMessageBox::RejectRole);
    gameOverDialog.exec();

    if (gameOverDialog.clickedButton() == restartButton) {
        m_game->startNewGame();
        m_statusValue->setText(tr("游戏进行中"));
    }
    m_board->setFocus();
}

} // namespace EatSnake
