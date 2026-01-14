#include "Window.h"

#include <iostream>

Window::Window(Game& game, Renderer& renderer, Timer& timer, unsigned int width, unsigned int height, std::string title)
    : game_(game), renderer_(renderer), timer_(timer), width_(width), height_(height), title_(title)
{

}

void Window::Run()
{
    window_ = sf::RenderWindow(sf::VideoMode({width_, height_}), title_);

    while (window_.isOpen())
    {
        timer_.Update();
        fpsCounter_.Update(timer_.GetElapsed());

        ProcessEvents();
        Update();
        Render();
        std::cout << "FPS: " << fpsCounter_.GetFPS() << std::endl;
    }
}

void Window::ProcessEvents()
{
    while (const std::optional event = window_.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window_.close();
        }
        else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                window_.close();
        }
    }
}

void Window::Update()
{
    while (timer_.HasUpdate(MS_PER_UPDATE))
    {
        game_.Update(MS_PER_UPDATE);
        timer_.Consume(MS_PER_UPDATE);
    }
}

void Window::Render()
{
    renderer_.Render(window_, game_.getBalls(), timer_.GetAlpha(MS_PER_UPDATE));
}


