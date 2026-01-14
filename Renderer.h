#ifndef COLLISIONTEST_RENDERER_H
#define COLLISIONTEST_RENDERER_H
#include <set>

#include "Ball.h"
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RenderWindow.hpp"


class Renderer
{

public:

    void Render(sf::RenderWindow& target, const std::vector<std::unique_ptr<Ball>>& balls, float alpha);
};


#endif //COLLISIONTEST_RENDERER_H