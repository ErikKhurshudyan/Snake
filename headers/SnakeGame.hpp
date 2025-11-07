#ifndef SNAKE_GAME_HPP
#define SNAKE_GAME_HPP

#include <SFML/Graphics.hpp>
#include <memory>
#include "Board.hpp"
#include "Menu.hpp"
#include "RecordsManager.hpp"

enum class GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    VICTORY,
    EXIT
};

class SnakeGame {
public:
    SnakeGame(const int width, const int height, const int cellSize);
    void run();

private:
    void processEvents();
    void update();
    void render();
    void handleInput();

    void startGame();
    void showMenu();
    void drawRecords();
    std::string enterPlayerName();

private:
    sf::RenderWindow window_;
    sf::Font font_;
    std::unique_ptr<Menu> menu_;
    Board board_;
    GameState state_;

    int width_;
    int height_;
    int cellSize_;
};

#endif // SNAKE_GAME_HPP

