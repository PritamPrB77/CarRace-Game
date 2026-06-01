#include"Car.h"

Car::Car()
{
    m_Position.x = 0;
    m_Position.y = 0;
    m_Speed = 0;
}

FloatRect Car::getPosition()
{
    return m_Sprite.getGlobalBounds();
}

Sprite Car::getSprite()
{
    return m_Sprite;
}

PlayerCar::PlayerCar(Texture& texture, float startX, float startY)
{
    m_Position.x = startX;
    m_Position.y = startY;
    m_Sprite.setTexture(texture);
    m_Sprite.setScale(0.45f, 0.45f);
    m_Sprite.setPosition(m_Position);
    m_Speed = 420.0f;
    m_MovingLeft = false;
    m_MovingRight = false;
    m_LeftLimit = 220.0f;
    m_RightLimit = 690.0f;
}

void PlayerCar::moveLeft()
{
    m_MovingLeft = true;
}

void PlayerCar::moveRight()
{
    m_MovingRight = true;
}

void PlayerCar::stopLeft()
{
    m_MovingLeft = false;
}

void PlayerCar::stopRight()
{
    m_MovingRight = false;
}

void PlayerCar::reset(float startX, float startY)
{
    m_Position.x = startX;
    m_Position.y = startY;
    m_Sprite.setPosition(m_Position);
}

void PlayerCar::update(Time dt)
{
    if (m_MovingLeft && m_Position.x > m_LeftLimit)
    {
        m_Position.x -= m_Speed * dt.asSeconds();
    }

    if (m_MovingRight && m_Position.x < m_RightLimit)
    {
        m_Position.x += m_Speed * dt.asSeconds();
    }

    if (m_Position.x < m_LeftLimit)
    {
        m_Position.x = m_LeftLimit;
    }

    if (m_Position.x > m_RightLimit)
    {
        m_Position.x = m_RightLimit;
    }

    m_Sprite.setPosition(m_Position);
}

EnemyCar::EnemyCar(Texture& texture, float startX, float startY, float speed)
{
    m_Position.x = startX;
    m_Position.y = startY;
    m_Sprite.setTexture(texture);
    m_Sprite.setScale(0.45f, 0.45f);
    m_Sprite.setPosition(m_Position);
    m_Speed = speed;
    m_Passed = false;
}

bool EnemyCar::isOffScreen(float height)
{
    return m_Position.y > height + 120;
}

bool EnemyCar::hasPassed()
{
    return m_Passed;
}

void EnemyCar::markPassed()
{
    m_Passed = true;
}

void EnemyCar::update(Time dt)
{
    m_Position.y += m_Speed * dt.asSeconds();
    m_Sprite.setPosition(m_Position);
}
