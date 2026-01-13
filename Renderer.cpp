#include "Renderer.h"

void Renderer::Render(sf::RenderWindow& target, std::shared_ptr<std::set<std::shared_ptr<Ball>>> balls, float alpha)
{
    target.clear();

    for (auto& ball : *balls)
    {
        BallState state = ball->getState();

        float x = state.ppx_ + (state.cpx_ - state.ppx_) * alpha;
        float y = state.ppy_ + (state.cpy_ - state.ppy_) * alpha;

        sf::CircleShape shape(state.radius_);
        shape.setOrigin({state.radius_, state.radius_});
        shape.setPosition({x, y});
        target.draw(shape);
    }

    target.display();
}
