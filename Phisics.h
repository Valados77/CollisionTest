#ifndef COLLISIONTEST_PHISICS_H
#define COLLISIONTEST_PHISICS_H
#include "Ball.h"


class Phisics
{
private:
    static float Dist(float x1, float y1, float x2, float y2);
public:
    static bool CollisionCheck(Ball& ball1, Ball& ball2);
    void CollisionResponse(Ball& ball1, Ball& ball2);

};


#endif //COLLISIONTEST_PHISICS_H


