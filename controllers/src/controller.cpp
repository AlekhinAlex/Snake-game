#include "../inc/controller.hpp"
#include <QKeyEvent>

namespace controller
{
    Controller::Controller(QObject *parent)
        : QObject(parent), gameTimer_(new QTimer(this))
    {
        connect(gameTimer_, &QTimer::timeout, this, &Controller::updateGame);
        gameTimer_->setInterval(100); // 100ms update interval
    }

    void Controller::handleKeyPress(int key)
    {
        switch (key)
        {
        case Qt::Key_W:
        case Qt::Key_Up:
            game_.setSnakeDirection(snake::direction::UP);
            break;
        case Qt::Key_S:
        case Qt::Key_Down:
            game_.setSnakeDirection(snake::direction::DOWN);
            break;
        case Qt::Key_A:
        case Qt::Key_Left:
            game_.setSnakeDirection(snake::direction::LEFT);
            break;
        case Qt::Key_D:
        case Qt::Key_Right:
            game_.setSnakeDirection(snake::direction::RIGHT);
            break;
        case Qt::Key_Space:
            if (game_.getPhase() == game::ONGOING)
            {
                pauseGame();
            }
            else
            {
                startGame();
            }
            break;
        case Qt::Key_R:
            restartGame();
            break;
        }
    }

    void Controller::startGame()
    {
        game_.setPhase(game::ONGOING);
        gameTimer_->start();
    }

    void Controller::pauseGame()
    {
        game_.setPhase(game::PAUSED);
        gameTimer_->stop();
    }

    void Controller::restartGame()
    {
        gameTimer_->stop();
        game_.reset();
        startGame();
    }

    void Controller::updateGame()
    {
        game_.update();
        emit gameStateChanged(game_.getStateForView());
    }

    game::GameState Controller::getGameState() const
    {
        return game_.getStateForView();
    }

}
