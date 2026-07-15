#include "kcircle.h"

KCircle::KCircle()
{

}

KCircle::KCircle(float radius)
{
    this->m_radius = radius;
}

float KCircle::getSquare() const
{
    return PI * m_radius * m_radius;
}

float KCircle::getCircumference() const
{
    return 2 * PI * m_radius;
}