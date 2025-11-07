#ifndef __BOARD_HPP__
#define __BOARD_HPP__

#include "Snake.hpp"
#include "Coordinate.hpp"
#include <SFML/Graphics.hpp>

class Board
{
public:
    Board(const int width, const int height, const int cellSize);

    void update();
    void draw(sf::RenderWindow& window);
    void reset();

    bool gameOver() const;
    bool victory()  const;
    int getScore()  const;

    void setSnakeDirection(Direction direction);

private:
    void spawnFood();
    void handleWallWrap();
    bool checkSelfCollision();

private:
    int width_;
    int height_;
    int cellSize_;
    Snake snake_;
    Coordinate foodPosition_;
    int score_;
    bool isGameOver_;
    bool isVictory_;
};

#endif /// __BOARD_HPP__

