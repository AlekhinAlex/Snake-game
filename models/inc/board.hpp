#pragma once
#include "snake.hpp"
#include "food.hpp"

namespace game
{
    class Board
    {
    private:
        int width_;
        int height_;
        snake::Snake snake_;
        food::Food food_;
        int score_ = 0;

    public:
        void reset();

    public:
        Board(int width = 10, int height = 10);

        void update();
        void spawnFood();
        bool checkWallCollision();
        void handleWallTeleport();
        bool checkFoodCollision() const;
        bool checkGameOver() const;

        int getWidth() const;
        int getHeight() const;
        int getScore() const;
        const snake::Snake &getSnake() const;
        snake::Snake &getSnake();
        const food::Food &getFood() const;
    };
}
