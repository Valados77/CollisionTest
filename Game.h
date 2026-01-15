#ifndef COLLISIONTEST_GAME_H
#define COLLISIONTEST_GAME_H
#include <memory>

#include "Ball.h"
#include "Timer.h"
#include "Phisics.h"

inline float MS_PER_UPDATE = 1.f/60.f;

class Game
{
private:
    std::vector<std::unique_ptr<Ball>> pBalls_;
    Timer timer_;
    Physics physics_;
    float width_;    float height_;
public:
    Game(float width, float height);

    void Start();

    void CreateObject(std::unique_ptr<Ball> pBall);

    //void ProcessInput();
    void Update(float t);
    //void Render(float alpha);

    void CheckCollisions();
    void AllWithAll();
    void SweepAndPrune();

    const std::vector<std::unique_ptr<Ball>>& getBalls()
    {
        return pBalls_;
    }
};

#endif //COLLISIONTEST_GAME_H