#include "Game.h"
#include "Renderer.h"
#include "Window.h"

int main()
{
    /*sf::RenderWindow window(sf::VideoMode({800, 600}), "New window");
    sf::Font font("DroidSans.ttf");
    sf::Text text(font);
    text.setCharacterSize(24); // in pixels, not points!
    text.setFillColor(sf::Color::Red);
    sf::Clock fpsClock;
    int frames = 0;
    float fps = 0.0f;

    while (window.isOpen())
    {
        frames++;
        if (fpsClock.getElapsedTime().asSeconds() >= 1.0f) {
            fps = frames / fpsClock.getElapsedTime().asSeconds(); // Вычисляем FPS
            frames = 0;
            fpsClock.restart();
        }

        window.clear();

        text.setString(std::to_string(fps));
        window.draw(text);

        window.display();
    }*/

    Game game(1000, 1000);
    Renderer renderer;
    Timer timer;
    Window window(game, renderer, timer, 1000, 1000, "Test");

    window.Run();

    return 0;
}
