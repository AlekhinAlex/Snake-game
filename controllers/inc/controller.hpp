#pragma once

#include <QObject>
#include <QTimer>
#include "../../models/inc/game.hpp"

namespace controller
{
    class Controller : public QObject
    {
        Q_OBJECT

    public:
        explicit Controller(QObject *parent = nullptr);
        ~Controller() override = default;

        void handleKeyPress(int key); // Изменено на int для Qt key codes
        void startGame();
        void pauseGame();
        void restartGame();

        game::GameState getGameState() const;

    signals:
        void gameStateChanged(const game::GameState &state);

    private slots:
        void updateGame();

    private:
        game::Game game_;
        QTimer *gameTimer_;
    };
}
