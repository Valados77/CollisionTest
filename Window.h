#ifndef COLLISIONTEST_WINDOW_H
#define COLLISIONTEST_WINDOW_H
#include "FPSCounter.h"
#include "Game.h"
#include "Renderer.h"
#include "SFML/Graphics/RenderWindow.hpp"


class Window : public std::enable_shared_from_this<Window>
{
private:
    sf::RenderWindow window_;
    Game& game_;
    Renderer& renderer_;
    Timer& timer_;
    FPSCounter fpsCounter_;
    unsigned int width_;
    unsigned int height_;
    std::string title_;

    void ProcessEvents();
    void Update();
    void Render();
public:
    Window(Game& game, Renderer& renderer, Timer& timer, unsigned int width, unsigned int height, std::string title);
    void Run();
};


#endif //COLLISIONTEST_WINDOW_H