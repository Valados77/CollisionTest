#include "Game.h"

#include <list>

Game::Game(float width, float height)
    : width_(width), height_(height)
{
    Start();
}

void Game::CreateObject(std::unique_ptr<Ball> pBall)
{
    pBalls_.push_back(std::move(pBall));
}

// void Game::RemoveObject(const std::shared_ptr<Ball>& pBall)
// {
//     pBalls_->erase(pBall);
// }

// void Game::ProcessInput()
// {
//
// }

void Game::Update(float t)
{
    for (auto& pBall : pBalls_)
    {
        pBall->Update(t, width_, height_);
    }
    CheckCollisions();
}

void Game::CheckCollisions()
{
    physics_.UniformGridParition(pBalls_);
}

void Game::Start()
{
    constexpr int cols = 10;
    constexpr int rows = 100;
    constexpr float radius = 5.0f;

    const float stepX = width_  / cols;
    const float stepY = height_ / rows;

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            float x = (col + 0.5f) * stepX;
            float y = (row + 0.5f) * stepY;
            
            x = std::clamp(x, radius, width_  - radius);
            y = std::clamp(y, radius, height_ - radius);

            CreateObject(std::make_unique<Ball>(x, y, radius));
        }
    }
}