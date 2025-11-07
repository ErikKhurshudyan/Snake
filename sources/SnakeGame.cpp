#include "../headers/SnakeGame.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>

SnakeGame::SnakeGame(const int width, const int height, const int cellSize)
    : window_(sf::VideoMode(width, height), "Snake Game"),
      font_(),
      menu_(nullptr),
      board_(width / cellSize, height / cellSize, cellSize),
      state_(GameState::MENU),
      width_(width),
      height_(height),
      cellSize_(cellSize)
{
    font_.loadFromFile("../OpenSans-Regular.ttf");
    menu_ = std::make_unique<Menu>(font_, window_.getSize().x, window_.getSize().y);
}

void SnakeGame::run() {
    sf::Clock clock;
    const sf::Time updateInterval = sf::seconds(0.15f);
    sf::Time timeSinceLastUpdate = sf::Time::Zero;

    while (window_.isOpen()) {
        handleInput();

        timeSinceLastUpdate += clock.restart();
        while (timeSinceLastUpdate > updateInterval) {
            timeSinceLastUpdate -= updateInterval;
            update();
        }

        render();
    }
}

void SnakeGame::handleInput() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        switch (state_) {
            case GameState::MENU:
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Up) menu_->moveUp();
                    if (event.key.code == sf::Keyboard::Down) menu_->moveDown();
                    if (event.key.code == sf::Keyboard::Enter) {
                        switch (menu_->getSelectedOption()) {
                            case MenuOption::PLAY: startGame(); break;
                            case MenuOption::RECORDS: drawRecords(); break;
                            case MenuOption::EXIT: window_.close(); break;
                        }
                    }
                }
                break;

            case GameState::PLAYING:
                if (event.type == sf::Event::KeyPressed) {
                    if (event.key.code == sf::Keyboard::Up) board_.setSnakeDirection(Direction::UP);
                    else if (event.key.code == sf::Keyboard::Down) board_.setSnakeDirection(Direction::DOWN);
                    else if (event.key.code == sf::Keyboard::Left) board_.setSnakeDirection(Direction::LEFT);
                    else if (event.key.code == sf::Keyboard::Right) board_.setSnakeDirection(Direction::RIGHT);
                }
                break;

            case GameState::GAME_OVER:
            case GameState::VICTORY:
                if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter) {
                    showMenu();
                }
                break;
            case  GameState::EXIT:
                  window_.close();
                  break;
        }
    }
}

void SnakeGame::update() {
    if (state_ == GameState::PLAYING) {
        board_.update();

        if (board_.gameOver() || board_.victory()) {
            std::string name = enterPlayerName();

            RecordsManager rm("records.json");
            rm.load();
            rm.addRecord({ name, board_.getScore() });

            state_ = board_.victory() ? GameState::VICTORY : GameState::GAME_OVER;
        }
    }
}

void SnakeGame::render() {
    window_.clear();

    if (state_ == GameState::MENU) {
        menu_->draw(window_);
    } else {
        board_.draw(window_);
    }

    window_.display();
}

void SnakeGame::startGame() {
    board_.reset();
    state_ = GameState::PLAYING;
}

void SnakeGame::showMenu() {
    state_ = GameState::MENU;
}

void SnakeGame::drawRecords() {
    window_.clear(sf::Color::Black);

    RecordsManager manager("records.json");
    manager.load();

    sf::Text title;
    title.setFont(font_);
    title.setString("Records");
    title.setCharacterSize(40);
    title.setFillColor(sf::Color::Yellow);
    title.setPosition(100, 30);
    window_.draw(title);

    const auto& records = manager.getRecords();
    for (size_t i = 0; i < records.size(); ++i) {
        sf::Text text;
        text.setFont(font_);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);
        text.setPosition(100, 80 + i * 30);
        text.setString(std::to_string(i + 1) + ". " + records[i].name + " - " + std::to_string(records[i].score));
        window_.draw(text);
    }

    window_.display();

    sf::Event event;
    while (window_.waitEvent(event)) {
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
            break;
    }

    showMenu();
}

std::string SnakeGame::enterPlayerName() {
    std::string name;
    sf::Text text;
    text.setFont(font_);
    text.setCharacterSize(32);
    text.setFillColor(sf::Color::White);
    text.setPosition(50, 100);

    sf::Text prompt;
    prompt.setFont(font_);
    prompt.setString("Enter your name:");
    prompt.setCharacterSize(36);
    prompt.setFillColor(sf::Color::Yellow);
    prompt.setPosition(50, 30);

    while (window_.isOpen()) {
        sf::Event event;
        while (window_.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window_.close();
                return "Unknown";
            }
            else if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode == '\b') {
                    if (!name.empty()) name.pop_back();
                } else if (event.text.unicode == '\r' || event.text.unicode == '\n') {
                    return name.empty() ? "Unknown" : name;
                } else if (event.text.unicode >= 32 && event.text.unicode < 128) {
                    if (name.size() < 16)
                        name += static_cast<char>(event.text.unicode);
                }
            }
        }

        text.setString(name);

        window_.clear(sf::Color::Black);
        window_.draw(prompt);
        window_.draw(text);
        window_.display();
    }

    return "Unknown";
}

