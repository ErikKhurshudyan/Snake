#include "../headers/Board.hpp"
#include <random>

Board::Board(const int width, const int height, const int cellSize)
    : width_(width)
    , height_(height)
    , cellSize_(cellSize)
    , snake_(width, height)
    , score_(0)
    , isGameOver_(false)
    , isVictory_(false)
{
    spawnFood();
}

void
Board::update()
{
    if (isGameOver_ || isVictory_) return;

    snake_.move();
    handleWallWrap();

    if (checkSelfCollision()) {
        isGameOver_ = true;
        return;
    }

    if (snake_.getHead() == foodPosition_) {
        snake_.grow();
        ++score_;

        if (snake_.size() == width_ * height_) {
            isVictory_ = true;
        } else {
            spawnFood();
        }
    }
}

void
Board::handleWallWrap()
{
    Coordinate head = snake_.getHead();

    if (head.getX() < 0) {
        head.setX(width_ - 1);
    } else if (head.getX() >= width_) {
        head.setX(0);
    }

    if (head.getY() < 0) {
        head.setY(height_ - 1);
    } else if (head.getY() >= height_) {
        head.setY(0);
    }

    snake_.getBody()[0] = head;
}

bool
Board::checkSelfCollision()
{
    const auto& body = snake_.getBody();
    const Coordinate& head = snake_.getHead();
    for (size_t i = 1; i < body.size(); ++i) {
        if (body[i] == head) {
            return true;
        }
    }
    return false;
}

void
Board::spawnFood()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> distX(0, width_ - 1);
    std::uniform_int_distribution<> distY(0, height_ - 1);

    do {
        foodPosition_ = Coordinate(distX(gen), distY(gen));
    } while (snake_.contains(foodPosition_));
}

void
Board::draw(sf::RenderWindow& window)
{
    const auto& body = snake_.getBody();
    const int bodySize = static_cast<int>(body.size());

    for (int i = 0; i < bodySize; ++i) {
        const Coordinate& segment = body[i];
        sf::RectangleShape rect(sf::Vector2f(cellSize_ - 1, cellSize_ - 1));
        rect.setFillColor(sf::Color::Green);
        rect.setPosition(sf::Vector2f(segment.getX() * cellSize_, segment.getY() * cellSize_));
        window.draw(rect);
    }

    sf::RectangleShape food(sf::Vector2f(cellSize_ - 1, cellSize_ - 1));
    food.setFillColor(sf::Color::Red);
    food.setPosition(sf::Vector2f(foodPosition_.getX() * cellSize_, foodPosition_.getY() * cellSize_));
    window.draw(food);
}

void
Board::setSnakeDirection(Direction direction)
{
    snake_.setDirection(direction);
}

void
Board::reset()
{
    snake_.reset();
    score_ = 0;
    isGameOver_ = false;
    isVictory_ = false;
    spawnFood();
}

bool
Board::gameOver() const
{
    return isGameOver_;
}

bool
Board::victory() const
{
    return isVictory_;
}

int
Board::getScore() const
{
    return score_;
}

