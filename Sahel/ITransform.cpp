#include "ITransform.h"

void ITransform::setAngle(float angle)
{
	angle = angle - getAngle();
	rotate(angle);
}

void ITransform::setPos(glm::vec2 pos)
{
	incrPos(pos - getPos());
}

void ITransform::setScale(glm::vec2 value)
{
	value = value / getScale();
	scale(value);
}

void ITransform::setCenter(glm::vec2 center)
{
	incrPos(center - getCenter());
}

void ITransform::incrScale(glm::vec2 value)
{
	value = (value / getScale()) + glm::vec2(1.0f);
	scale(value);
}