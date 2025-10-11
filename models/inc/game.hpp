#pragma once
#include "snake.hpp"
#include "board.hpp"
#include "gameState.hpp"

namespace game
{
    class Game
    {
    public:
        Game();
        ~Game() = default;

        void reset();
        void update();
        void togglePause();
        void setSnakeDirection(snake::direction direction);
        void setPhase(gamePhase phase) { phase_ = phase; }

        int getScore() const { return board_.getScore(); }
        gamePhase getPhase() const { return phase_; }
        GameState getStateForView() const;

    private:
        gamePhase phase_ = gamePhase::PAUSED;
        Board board_;
        gamePhase phase;
        int boardWidth;
        int boardHeight;
    };

}