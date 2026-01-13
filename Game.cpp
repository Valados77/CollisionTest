#include "Game.h"

Game::Game()
{
    pBalls_ = std::make_shared<std::set<std::shared_ptr<Ball>>>();

    auto ballOne = std::make_shared<Ball>(400, 400, 50);
    CreateObject(ballOne);
    auto ball2 = std::make_shared<Ball>(100, 400, 25);
    CreateObject(ball2);
}

void Game::CreateObject(std::shared_ptr<Ball> pBall)
{
    pBalls_->insert(pBall);
}

void Game::RemoveObject(const std::shared_ptr<Ball>& pBall)
{
    pBalls_->erase(pBall);
}

// void Game::ProcessInput()
// {
//
// }

void Game::Update(float t)
{
    for (auto pBall : *pBalls_)
    {
        pBall->Update(t);
    }
    CheckCollisions();
}

void Game::CheckCollisions()
{
    auto& balls = *pBalls_;

    for (auto it1 = balls.begin(); it1 != balls.end(); ++it1)
    {
        Ball& ball1 = **it1;

        auto it2 = it1;
        ++it2;

        for (; it2 != balls.end(); ++it2)
        {
            Ball& ball2 = **it2;

            phisics_.CollisionResponse(ball1, ball2);
        }
    }
}

// void Game::Start()
// {

// }