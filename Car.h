#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;

class Car
{
protected:
    Vector2f m_Position;
    Sprite m_Sprite;
    float m_Speed;

public:
    Car();
    FloatRect getPosition();
    Sprite getSprite();
    virtual void update(Time dt) = 0;
};

class PlayerCar : public Car
{
private:
    bool m_MovingLeft;
    bool m_MovingRight;
    float m_LeftLimit;
    float m_RightLimit;

public:
    PlayerCar(Texture& texture, float startX, float startY);
    void moveLeft();
    void moveRight();
    void stopLeft();
    void stopRight();
    void reset(float startX, float startY);
    void update(Time dt);
};

class EnemyCar : public Car
{
private:
    bool m_Passed;

public:
    EnemyCar(Texture& texture, float startX, float startY, float speed);
    bool isOffScreen(float height);
    bool hasPassed();
    void markPassed();
    void update(Time dt);
};
