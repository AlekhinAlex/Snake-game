#pragma once

#include "position.hpp"
#include <vector>

namespace snake
{
    enum direction
    {
        UP,
        DOWN,
        LEFT,
        RIGHT
    };

    class Snake
    {
    private:
        std::vector<position::Position> body_;
        direction currentDirection_ = direction::RIGHT;
        bool shouldGrow_ = false;

    public:
        Snake();
        ~Snake();

        void move();
        void grow();
        bool checkSelfCollision() const;
        bool isOnPosition(const position::Position &pos) const;

        const std::vector<position::Position> &getBody() const;
        direction getDirection() const;
        void setDirection(direction newDirection);
        position::Position getHead() const;
        void setHead(position::Position newPos);
    };
}
