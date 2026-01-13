#ifndef COLLISIONTEST_TIMER_H
#define COLLISIONTEST_TIMER_H
#include "SFML/System/Clock.hpp"


class Timer
{
private:
    sf::Clock clock_;
    float lag_;
    float previous_;
    float current_;
    float elapsed_;
public:
    Timer();

    void Update();
    bool HasUpdate(const float& dt) const;
    void Consume(const float& dt);
    float GetAlpha(const float& dt) const;
    float GetElapsed()
    {
        return elapsed_;
    }
};


#endif //COLLISIONTEST_TIMER_H