#include "Ball.h"

Ball::Ball(float px, float py, float r) :
state_(px, py, r),
vx_(100.f), vy_(50.f),
ax_(0.f),   ay_(0.f),
m_(r) {}

void Ball::Update(float t, float width, float height)
{
    vx_ = vx_ + ax_ * t;
    vy_ = vy_ + ay_ * t;

    state_.ppx_ = state_.cpx_;
    state_.ppy_ = state_.cpy_;

    state_.cpx_ = state_.cpx_ + vx_ * t;
    state_.cpy_ = state_.cpy_ + vy_ * t;

    if (state_.cpx_ + state_.radius_ > width)
    {
        state_.cpx_ = width - state_.radius_;
        vx_ = -vx_;
    }
    else if (state_.cpx_ - state_.radius_ < 0.f)
    {
        state_.cpx_ = state_.radius_;
        vx_ = -vx_;
    }
    if (state_.cpy_ + state_.radius_ > height)
    {
        state_.cpy_ = height - state_.radius_;
        vy_ = -vy_;
    }
    else if (state_.cpy_ - state_.radius_ < 0.f)
    {
        state_.cpy_ = state_.radius_;
        vy_ = -vy_;
    }

}

// void Ball::Render(float alpha)
// {
//     float ix = state_.ppx_ + (state_.cpx_ - state_.ppx_) * alpha;
//     float iy = state_.ppy_ + (state_.cpy_ - state_.ppy_) * alpha;
// }

