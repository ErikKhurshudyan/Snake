#include <SFML/Graphics.hpp>
#include "../headers/SnakeGame.hpp"

int
main()
{
    SnakeGame game(600, 600, 20);
    game.run();
    return 0;
}

