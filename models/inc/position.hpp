#pragma once

namespace position
{

    class Position
    {
    private:
        int x_;
        int y_;

    public:
        Position(int x_ = 0, int y_ = 0);
        ~Position();

        int getX() const;
        int getY() const;
        void setX(const int newX);
        void setY(const int newY);

        bool operator==(const Position &other) const;
        bool operator!=(const Position &other) const;
        Position &operator=(const Position &other);
    };
}
