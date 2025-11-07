#ifndef __MENU_HPP__
#define __MENU_HPP__

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Text.hpp>
#include <vector>
#include <string>

enum class MenuOption
{
    PLAY,
    RECORDS,
    EXIT
};

class Menu
{
public:
    Menu(sf::Font& font, const int windowWidth, const int windowHeight);

    void draw(sf::RenderWindow& window);
    void moveUp();
    void moveDown();
    MenuOption getSelectedOption() const;

private:
    std::vector<sf::Text> options_;
    int selectedIndex_;
};

#endif // __MENU_HPP__

