#include "../inc/position.hpp"

// Definitions must not repeat default parameter values (they belong in the header)
position::Position::Position(int x, int y) : x_(x), y_(y) {}

position::Position::~Position() = default;

int position::Position::getX() const
{
    return x_;
}

int position::Position::getY() const
{
    return y_;
}

void position::Position::setX(const int newX)
{
    x_ = newX;
}

void position::Position::setY(const int newY)
{
    y_ = newY;
}

bool position::Position::operator==(const position::Position &other) const
{
    return x_ == other.x_ && y_ == other.y_;
}

bool position::Position::operator!=(const position::Position &other) const
{
    return !(*this == other);
}

position::Position &position::Position::operator=(const position::Position &other)
{
    if (this != &other)
    {
        x_ = other.x_;
        y_ = other.y_;
    }
    return *this;
}