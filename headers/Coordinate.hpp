#ifndef __COORDINATE_HPP__
#define __COORDINATE_HPP__

#include <cassert>

class Coordinate
{
public:
    Coordinate(const int x = 0, const int y = 0);
    Coordinate(const Coordinate& rhv);

    Coordinate& operator=(const Coordinate& rhv);

    bool operator==(const Coordinate& rhv) const;
    
    void addX();
    void addY();
    void subtractX();
    void subtractY();

    void setX(const int x);
    void setY(const int y);

    int getX() const;
    int getY() const;
    
private:
    int x_;
    int y_;
};

#endif /// __COORDINATE_HPP__

