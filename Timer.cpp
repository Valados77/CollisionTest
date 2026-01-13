#include "Timer.h"

#include "SFML/System/Time.hpp"

Timer::Timer()
    : lag_(0), previous_(0), current_(0), elapsed_(0)
{

}

void Timer::Update()
{
    current_ = clock_.getElapsedTime().asSeconds();
    elapsed_ = current_ - previous_;
    previous_ = current_;
    lag_ += elapsed_;
}

bool Timer::HasUpdate(const float& dt) const
{
    return lag_ >= dt;
}

void Timer::Consume(const float& dt)
{
    lag_ -= dt;
}

float Timer::GetAlpha(const float& dt) const
{
    return lag_ / dt;
}