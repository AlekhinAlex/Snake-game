#include "../inc/board.hpp"

game::Board::Board(int width, int height) : width_(width), height_(height)
{
    spawnFood();
}

void game::Board::reset()
{
    score_ = 0;
    snake_ = snake::Snake(); // Reset snake to initial state
    spawnFood();
}

void game::Board::spawnFood()
{
    food_.respawn(width_, height_, snake_.getBody());
}

bool game::Board::checkWallCollision()
{
    // Check if the snake head is outside the board bounds
    const auto head = snake_.getHead();

    if (head.getX() < 0 || head.getX() >= width_)
    {
        return true;
    }

    if (head.getY() < 0 || head.getY() >= height_)
    {
        return true;
    }

    return false;
}

void game::Board::handleWallTeleport()
{
    auto head = snake_.getHead();

    if (head.getX() < 0)
    {
        head.setX(width_ - 1);
    }
    else if (head.getX() >= width_)
    {
        head.setX(0);
    }
    if (head.getY() < 0)
    {
        head.setY(height_ - 1);
    }
    else if (head.getY() >= height_)
    {
        head.setY(0);
    }

    snake_.setHead(head);
}

bool game::Board::checkFoodCollision() const
{
    if (snake_.getHead() == food_.getPosition())
    {
        return true;
    }
    return false;
}

void game::Board::update()
{
    snake_.move();

    if (checkWallCollision())
    {
        handleWallTeleport();
    }

    if (checkFoodCollision())
    {
        score_ += 10;
        snake_.grow();
        food_.setEaten();
        spawnFood();
    }
}

int game::Board::getWidth() const
{
    return width_;
}
int game::Board::getHeight() const
{
    return height_;
}
int game::Board::getScore() const
{
    return score_;
}

const snake::Snake &game::Board::getSnake() const
{
    return snake_;
}

snake::Snake &game::Board::getSnake()
{
    return snake_;
}

const food::Food &game::Board::getFood() const
{
    return food_;
}

bool game::Board::checkGameOver() const
{
    return snake_.checkSelfCollision() || score_ == 1000;
}