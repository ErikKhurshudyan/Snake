#include "../headers/Menu.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

Menu::Menu(sf::Font& font, const int windowWidth, const int windowHeight)
    : selectedIndex_(0) {
    
    std::vector<sf::String> labels = { "Play", "Records", "Exit" };

    for (int i = 0; i < static_cast<int>(labels.size()); ++i) {
        sf::Text text(labels[i], font, 36);
        text.setFillColor(i == selectedIndex_ ? sf::Color::Red : sf::Color::White);

        float x = static_cast<float>(windowWidth) / 2.f - 60.f;
        float y = static_cast<float>(windowHeight) / 2.f + static_cast<float>(i * 50);

        text.setPosition(sf::Vector2f(x, y));
        options_.push_back(text);
    }
}

void Menu::draw(sf::RenderWindow& window) {
    for (const auto& option : options_) {
        window.draw(option);
    }
}

void Menu::moveUp() {
    if (selectedIndex_ > 0) {
        options_[selectedIndex_].setFillColor(sf::Color::White);
        --selectedIndex_;
        options_[selectedIndex_].setFillColor(sf::Color::Red);
    }
}

void Menu::moveDown() {
    if (selectedIndex_ < static_cast<int>(options_.size()) - 1) {
        options_[selectedIndex_].setFillColor(sf::Color::White);
        ++selectedIndex_;
        options_[selectedIndex_].setFillColor(sf::Color::Red);
    }
}

MenuOption Menu::getSelectedOption() const {
    return static_cast<MenuOption>(selectedIndex_);
}
