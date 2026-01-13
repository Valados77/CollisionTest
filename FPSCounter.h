#ifndef COLLISIONTEST_FPSCOUNTER_H
#define COLLISIONTEST_FPSCOUNTER_H


class FPSCounter
{
private:
    int frameCount_ = 0;
    float elapsedTime_ = 0.f;
    float fps_ = 0.f;
public:
    void Update(float dt)
    {
        frameCount_++;
        elapsedTime_ += dt;

        if (elapsedTime_ >= 1.f)
        {
            fps_ = frameCount_ / elapsedTime_;
            frameCount_ = 0;
            elapsedTime_ = 0.f;
        }
    }

    float GetFPS() const { return fps_; }
};


#endif //COLLISIONTEST_FPSCOUNTER_H