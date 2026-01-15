#include "Phisics.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <memory>
#include <vector>

#include "KDTree.h"
#include "glm/fwd.hpp"
#include "glm/geometric.hpp"
#include "glm/vec2.hpp"

struct KDNode;

float Physics::Dist(float x1, float y1, float x2, float y2)
{
    return std::sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}
bool Physics::CollisionCheck(Ball& ball1, Ball& ball2)
{
    return Dist(ball1.getState().cpx_,
        ball1.getState().cpy_,
        ball2.getState().cpx_,
        ball2.getState().cpy_)
    <= ball1.getState().radius_ + ball2.getState().radius_;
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

void Physics::AllWithAll(std::vector<std::unique_ptr<Ball>>& pBalls)
{
    auto& balls = pBalls;
    for (auto it1 = balls.begin(); it1 != balls.end(); ++it1)
    {
        std::unique_ptr<Ball>& ball1 = *it1;
        auto it2 = it1;
        ++it2;
        for (; it2 != balls.end(); ++it2)
        {
            std::unique_ptr<Ball>& ball2 = *it2;
            CollisionResponse(*ball1, *ball2);
        }
    }
}
void Physics::SweepAndPrune(std::vector<std::unique_ptr<Ball>>& pBalls)
{
    size_t n = pBalls.size();
    if (n < 2) return;

    std::sort(pBalls.begin(), pBalls.end(),
              [](const std::unique_ptr<Ball>& a, const std::unique_ptr<Ball>& b)
              { return a->getState().cpx_ < b->getState().cpx_; });

    std::vector<size_t> activeIndices;
    activeIndices.reserve(n);

    for (size_t i = 0; i < n; ++i)
    {
        std::unique_ptr<Ball>& current = pBalls[i];
        float currentMinX = current->getState().cpx_ - current->getState().radius_;

        // Удаляем из active все, чей maxX < currentMinX
        size_t k = 0;
        while (k < activeIndices.size())
        {
            std::unique_ptr<Ball>& other = pBalls[activeIndices[k]];
            float otherMaxX = other->getState().cpx_ + other->getState().radius_;
            if (otherMaxX < currentMinX)
            {
                activeIndices[k] = activeIndices.back();
                activeIndices.pop_back();
            }
            else
            {
                ++k;
            }
        }

        for (size_t idx : activeIndices)
        {
            CollisionResponse(*pBalls[idx], *pBalls[i]);
        }


        activeIndices.push_back(i);
    }
}
void Physics::UniformGridParition(std::vector<std::unique_ptr<Ball>>& pBalls_)
{
    constexpr int COLS = 100;
    constexpr int ROWS = 100;
    constexpr float CELL_SIZE = 100.0f;

    using Cell = std::vector<Ball*>;
    std::array<std::array<Cell, COLS>, ROWS> grid;

    auto& balls = pBalls_;
    for (auto it1 = balls.begin(); it1 != balls.end(); ++it1)
    {
        std::unique_ptr<Ball>& ball = *it1;

        float minX = ball->getState().cpx_ - ball->getState().radius_;
        float maxX = ball->getState().cpx_ + ball->getState().radius_;
        float minY = ball->getState().cpy_ - ball->getState().radius_;
        float maxY = ball->getState().cpy_ + ball->getState().radius_;

        int x0 = static_cast<int>(std::floor(minX / CELL_SIZE));
        int x1 = static_cast<int>(std::floor((maxX - 1e-6f) / CELL_SIZE));
        int y0 = static_cast<int>(std::floor(minY / CELL_SIZE));
        int y1 = static_cast<int>(std::floor((maxY - 1e-6f) / CELL_SIZE));

        x0 = std::clamp(x0, 0, COLS - 1);
        x1 = std::clamp(x1, 0, COLS - 1);
        y0 = std::clamp(y0, 0, ROWS - 1);
        y1 = std::clamp(y1, 0, ROWS - 1);

        for (int x = x0; x <= x1; ++x)
        {
            for (int y = y0; y <= y1; ++y)
            {
                grid[x][y].push_back(ball.get());
            }
        }
    }

    for (int x = 0; x < COLS; ++x)
    {
        for (int y = 0; y < ROWS; ++y)
        {
            auto& cell = grid[x][y];

            const size_t count = cell.size();
            if (count < 2)
                continue;

            for (size_t i = 0; i < count; ++i)
            {
                for (size_t j = i + 1; j < count; ++j)
                {
                    CollisionResponse(*cell[i], *cell[j]);
                }
            }
        }
    }

    for (auto& row : grid)
        for (auto& cell : row)
            cell.clear();
}

// void Physics::KDTrees(std::vector<std::unique_ptr<Ball>>& pBalls_)
// {
//
// }