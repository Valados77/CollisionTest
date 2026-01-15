#ifndef COLLISIONTEST_PHISICS_H
#define COLLISIONTEST_PHISICS_H
#include <memory>
#include <bits/stl_vector.h>

#include "Ball.h"


class Physics
{
private:
    static float Dist(float x1, float y1, float x2, float y2);
    static bool CollisionCheck(Ball& ball1, Ball& ball2);
    void CollisionResponse(Ball& ball1, Ball& ball2);

public:
    void AllWithAll(std::vector<std::unique_ptr<Ball>>& pBalls);
    void SweepAndPrune(std::vector<std::unique_ptr<Ball>>& pBalls);
    void UniformGridParition(std::vector<std::unique_ptr<Ball>>& pBalls_);
    //void KDTrees(std::vector<std::unique_ptr<Ball>>& pBalls_);
};


#endif //COLLISIONTEST_PHISICS_H


