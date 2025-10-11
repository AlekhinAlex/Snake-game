#include "../inc/food.hpp"

food::Food::Food() : rd(), gen(rd()) {}

food::Food::~Food() = default;

position::Position food::Food::getRandomPosition(int maxX, int maxY)
{
    std::uniform_int_distribution<int> distX(0, maxX - 1);
    std::uniform_int_distribution<int> distY(0, maxY - 1);

    return position::Position(distX(gen), distY(gen));
}

void food::Food::respawn(int maxX, int maxY, const std::vector<position::Position> &occupiedPositions)
{
    position::Position newPos;
    bool positionValid;
    int attempts = 0;
    const int MAX_ATTEMPTS = 100;

    do
    {
        positionValid = true;
        newPos = getRandomPosition(maxX, maxY);

        for (const auto &pos : occupiedPositions)
        {
            if (pos == newPos)
            {
                positionValid = false;
                break;
            }
        }

        attempts++;
    } while (!positionValid && attempts < MAX_ATTEMPTS);

    position_ = newPos;
}

const position::Position &food::Food::getPosition() const
{
    return position_;
}

bool food::Food::isEaten() const
{
    return eaten_;
}

void food::Food::setEaten()
{
    eaten_ = true;
}
