#ifndef COLLISIONTEST_GAME_H
#define COLLISIONTEST_GAME_H
#include <memory>
#include <set>

#include "Ball.h"
#include "Timer.h"
#include "Phisics.h"

inline float MS_PER_UPDATE = 1.f/60.f;

class Game
{
private:
    std::shared_ptr<std::set<std::shared_ptr<Ball>>> pBalls_;
    Timer timer_;
    Phisics phisics_;
public:
    Game();

    //void Start();

    void CreateObject(std::shared_ptr<Ball> pBall);
    void RemoveObject(const std::shared_ptr<Ball>& pBall);

    //void ProcessInput();
    void Update(float t);
    //void Render(float alpha);

    void CheckCollisions();

    std::shared_ptr<std::set<std::shared_ptr<Ball>>> GetBalls()
    {
        return pBalls_;
    }
};

#endif //COLLISIONTEST_GAME_H