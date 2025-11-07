#include "../headers/Coordinate.hpp"
#include <cassert>

Coordinate::Coordinate(const int x, const int y)
{
    setX(x);
    setY(y);
}

Coordinate::Coordinate(const Coordinate& rhv)
    : x_(rhv.getX())
    , y_(rhv.getY())
{}

Coordinate&
Coordinate::operator=(const Coordinate& rhv)
{
    if (this != &rhv) {
        setX(rhv.getX());
        setY(rhv.getY());
    }
    return *this;
}

bool
Coordinate::operator==(const Coordinate& rhv) const
{
    return (getX() == rhv.getX() && getY() == rhv.getY());
}

void
Coordinate::addX()
{
    ++x_;
}

void
Coordinate::addY()
{
    ++y_;
}

void
Coordinate::subtractX()
{
    --x_;
}

void
Coordinate::subtractY()
{
    --y_;
}

void
Coordinate::setX(const int x)
{
    x_ = x;
}

void
Coordinate::setY(const int y)
{
    y_ = y;
}

int
Coordinate::getX() const
{
    return x_;
}

int
Coordinate::getY() const
{
    return y_;
}

