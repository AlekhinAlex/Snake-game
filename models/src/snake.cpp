#include "../inc/snake.hpp"
#include <algorithm>
#include <stdexcept>

snake::Snake::Snake()
{
    body_.push_back(position::Position(5, 5));
    body_.push_back(position::Position(4, 5));
    body_.push_back(position::Position(3, 5));
}

snake::Snake::~Snake() = default;

void snake::Snake::move()
{
    if (body_.empty())
    {
        throw std::runtime_error("Snake body_ cannot be empty");
    }

    auto newHead = body_.front();

    switch (currentDirection_)
    {
    case direction::UP:
    {
        newHead.setY(newHead.getY() - 1);
        break;
    }

    case direction::DOWN:
    {
        newHead.setY(newHead.getY() + 1);
        break;
    }

    case direction::RIGHT:
    {
        newHead.setX(newHead.getX() + 1);
        break;
    }
    case direction::LEFT:
    {
        newHead.setX(newHead.getX() - 1);
        break;
    }
    default:
        throw std::invalid_argument("Invalid direction");
    }

    body_.insert(body_.begin(), newHead);

    if (!shouldGrow_)
    {
        body_.pop_back();
    }
    else
    {
        shouldGrow_ = false;
    }
}

void snake::Snake::grow()
{
    shouldGrow_ = true;
}

bool snake::Snake::checkSelfCollision() const
{
    if (body_.size() < 4)
    {
        return false; // No self-collision possible with less than 4 segments
    }

    const auto &head = body_.front();
    return std::any_of(body_.cbegin() + 1,
                       body_.cend(),
                       [&head](const position::Position &position)
                       { return head == position; });
}

bool snake::Snake::isOnPosition(const position::Position &pos) const
{
    return std::any_of(body_.cbegin(),
                       body_.cend(),
                       [&pos](const position::Position &position)
                       { return pos == position; });
}

const std::vector<position::Position> &snake::Snake::getBody() const
{
    return body_;
}

snake::direction snake::Snake::getDirection() const
{
    return currentDirection_;
}

void snake::Snake::setDirection(direction newDirection)
{
    // Prevent the snake from reversing directly
    if ((currentDirection_ == direction::UP && newDirection == direction::DOWN) ||
        (currentDirection_ == direction::DOWN && newDirection == direction::UP) ||
        (currentDirection_ == direction::LEFT && newDirection == direction::RIGHT) ||
        (currentDirection_ == direction::RIGHT && newDirection == direction::LEFT))
    {
        return;
    }

    currentDirection_ = newDirection;
}

position::Position snake::Snake::getHead() const
{
    if (body_.empty())
    {
        throw std::runtime_error("Snake body_ cannot be empty");
    }
    return body_.front();
}

void snake::Snake::setHead(position::Position newPos)
{
    if (body_.empty())
    {
        throw std::runtime_error("Snake body_ cannot be empty");
    }
    body_.front() = newPos;
}