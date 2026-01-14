#include "Game.h"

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

// void Game::CheckCollisions()
// {
//     auto& balls = pBalls_;
//     for (auto it1 = balls.begin(); it1 != balls.end(); ++it1)
//     {
//         Ball& ball1 = *it1;
//         auto it2 = it1;
//         ++it2;
//         for (; it2 != balls.end(); ++it2)
//         {
//             Ball& ball2 = *it2;
//             phisics_.CollisionResponse(ball1, ball2);
//         }
//     }
// }

void Game::CheckCollisions()
{
    size_t n = pBalls_.size();
    if (n < 2) return;

    std::sort(pBalls_.begin(), pBalls_.end(),
              [](const std::unique_ptr<Ball>& a, const std::unique_ptr<Ball>& b)
              { return a->getState().cpx_ < b->getState().cpx_; });

    std::vector<size_t> activeIndices;
    activeIndices.reserve(n);

    for (size_t i = 0; i < n; ++i)
    {
        std::unique_ptr<Ball>& current = pBalls_[i];
        float currentMinX = current->getState().cpx_ - current->getState().radius_;

        // Удаляем из active все, чей maxX < currentMinX
        size_t k = 0;
        while (k < activeIndices.size())
        {
            std::unique_ptr<Ball>& other = pBalls_[activeIndices[k]];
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
            physics_.CollisionResponse(*pBalls_[idx], *pBalls_[i]);
        }


        activeIndices.push_back(i);
    }
}

void Game::Start()
{
    for (int i = 0; i <= 500; ++i)
    {
        CreateObject(std::make_unique<Ball>(
            (width_ / 100) * static_cast<int>(i % 100),
            (height_ / 100) * static_cast<int>((i - i % 100) / 100), 5));
    }
}