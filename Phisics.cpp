#include "Phisics.h"

#include <cmath>

#include "glm/fwd.hpp"
#include "glm/geometric.hpp"
#include "glm/vec2.hpp"

float Physics::Dist(float x1, float y1, float x2, float y2)
{
    return std::sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void Physics::CollisionResponse(Ball& ball1, Ball& ball2)
{
    if (CollisionCheck(ball1, ball2))
    {
        glm::fvec2 v1(ball1.getVx(), ball1.getVy());
        glm::fvec2 v2(ball2.getVx(), ball2.getVy());
        glm::fvec2 C1(ball1.getState().cpx_, ball1.getState().cpy_);
        glm::fvec2 C2(ball2.getState().cpx_, ball2.getState().cpy_);

        glm::fvec2 newv1 = v1 -
            ((2 * ball2.getM()) / (ball1.getM() + ball2.getM())) *
                glm::dot((v1 - v2), (C1 - C2)) / glm::dot((C1 - C2), (C1 - C2)) *
                    (C1 - C2);
        glm::fvec2 newv2 = v2 -
            ((2 * ball1.getM()) / (ball1.getM() + ball2.getM())) *
                glm::dot((v2 - v1), (C2 - C1)) / glm::dot((C2 - C1), (C2 - C1)) *
                    (C2 - C1);

        ball1.setVx(newv1.x);
        ball1.setVy(newv1.y);
        ball2.setVx(newv2.x);
        ball2.setVy(newv2.y);
     }
}

bool Physics::CollisionCheck(Ball& ball1, Ball& ball2)
{
    return Dist(ball1.getState().cpx_,
        ball1.getState().cpy_,
        ball2.getState().cpx_,
        ball2.getState().cpy_)
    <= ball1.getState().radius_ + ball2.getState().radius_;
}
