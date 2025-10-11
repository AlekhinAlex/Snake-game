#pragma once

#include "position.hpp"
#include <random>
#include <vector>

namespace food
{
    class Food
    {
    private:
        position::Position position_;
        bool eaten_ = false;

        std::random_device rd;
        std::mt19937 gen;

        position::Position getRandomPosition(const int maxX, const int maxY);

    public:
        Food();
        ~Food();
        void respawn(int maxX, int maxY, const std::vector<position::Position> &occupiedPositions);
        bool isEaten() const;
        void setEaten();

        const position::Position &getPosition() const;
    };
}