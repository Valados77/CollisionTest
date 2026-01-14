#ifndef COLLISIONTEST_BALL_H
#define COLLISIONTEST_BALL_H

struct BallState
{
    BallState(float px, float py, float r) :
    radius_(r),
    ppx_(px),  ppy_(py),
    cpx_(px),  cpy_(py) {}
    float radius_;
    float ppx_; float ppy_;
    float cpx_; float cpy_;
};

class Ball
{
private:
    BallState state_;
    float vx_; float vy_;
    float ax_; float ay_;
    float m_;
public:
    Ball(float px, float py, float r);
    void Update(float t, float width, float height);
    //void Render(float alpha);
    BallState getState()
    {
        return state_;
    }
    float getVx()
    {
        return vx_;
    }
    void setVx(float vx)
    {
        vx_ = vx;
    }
    float getVy()
    {
        return vy_;
    }
    void setVy(float vy)
    {
        vy_ = vy;
    }
    float getM()
    {
        return m_;
    }

    void moveBy(float x, float y)
    {
        state_.cpx_ += x;
        state_.cpy_ += y;
    }

};


#endif //COLLISIONTEST_BALL_H