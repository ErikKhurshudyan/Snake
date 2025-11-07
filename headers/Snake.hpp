#ifndef __SNAKE_HPP__
#define __SNAKE_HPP__

#include <vector>
#include "Coordinate.hpp"

enum Direction { UP, DOWN, LEFT, RIGHT };

class Snake
{
public:
    Snake(const int boardWidth, const int boardHeight);

    void move();
    void grow();
    void reset();
    void setDirection(Direction direction);
    Direction getDirection() const;

    const Coordinate& getHead() const;
    std::vector<Coordinate>& getBody();
    bool contains(const Coordinate& position) const;
    int size() const;

private:
    std::vector<Coordinate> body_;
    Direction direction_;
    int boardWidth_;
    int boardHeight_;
};

#endif /// __SNAKE_HPP__

