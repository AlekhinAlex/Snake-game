#pragma once
#include <vector>
#include "position.hpp"

namespace game
{
    enum gamePhase
    {
        ONGOING,
        PAUSED,
        GAME_OVER
    };

    struct GameState
    {
        std::vector<position::Position> snakeBody;
        position::Position foodPosition;
        position::Position snakeHead;
        int score;
        gamePhase phase;
        int boardWidth;
        int boardHeight;
    };
}