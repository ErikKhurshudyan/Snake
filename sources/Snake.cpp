#include "../headers/Snake.hpp"

Snake::Snake(const int boardWidth, const int boardHeight)
    : direction_(RIGHT)
    , boardWidth_(boardWidth)
    , boardHeight_(boardHeight)
{
    reset();
}

void
Snake::reset()
{
    body_.clear();
    body_.push_back(Coordinate(boardWidth_ / 2, boardHeight_ / 2));
    direction_ = RIGHT;
}

void
Snake::setDirection(Direction direction)
{
    if ((UP    == direction && direction_ != DOWN) ||
        (DOWN  == direction && direction_ != UP)   ||
        (LEFT  == direction && direction_ != RIGHT)||
        (RIGHT == direction && direction_ != LEFT)) {
        direction_ = direction;
    }
}

Direction
Snake::getDirection() const
{
    return direction_;
}

void
Snake::move()
{
    Coordinate head = body_.front();
    switch (direction_) {
    case UP:    head.subtractY(); break;
    case DOWN:  head.addY();      break;
    case LEFT:  head.subtractX(); break;
    case RIGHT: head.addX();      break;
    }

    body_.insert(body_.begin(), head);
    body_.pop_back();
}

void
Snake::grow()
{
    Coordinate head = body_.front();
    switch (direction_) {
    case UP:    head.subtractY(); break;
    case DOWN:  head.addY();      break;
    case LEFT:  head.subtractX(); break;
    case RIGHT: head.addX();      break;
    }

    body_.insert(body_.begin(), head);
}

const Coordinate&
Snake::getHead() const
{
    return body_.front();
}

std::vector<Coordinate>&
Snake::getBody()
{
    return body_;
}

bool
Snake::contains(const Coordinate& position) const
{
    const int size = static_cast<int>(body_.size());
    for (int i = 0; i < size; ++i) {
        if (body_[i] == position) {
            return true;
        }
    }
    return false;
}

int
Snake::size() const
{
    return static_cast<int>(body_.size());
}

