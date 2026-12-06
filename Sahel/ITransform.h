/*!
* \file ITransform.h
* \brief Transformation interface.
* It contents all the virtual transformation methods and
* should be used for objects wich need to proceed a transformation.
* \author Ndongmo Silatsa Fabrice
* \date 16-05-2017
* \version 2.0
*/

#pragma once

#include "Move2D.h"
#include "MoveChange.h"

class ITransform
{
public:

	virtual float getAngle() const = 0;
	virtual glm::vec2 getPos() const = 0;
	virtual glm::vec2 getDims() const = 0;
	virtual glm::vec2 getScale() const = 0;
	virtual glm::vec2 getCenter() const = 0;

	glm::vec2 getHalfDims() const { return getDims() * 0.5f; }

	virtual void rotate(float angle) = 0;
	virtual void incrPos(glm::vec2 pos) = 0;
	virtual void scale(glm::vec2 scale) = 0;

	virtual void apply(const MoveChange& m) {}
	virtual void move(const Move2D& m, glm::vec2 pos) {}
	virtual void rotate(float angle, glm::vec2 pos) {}
	virtual void scale(glm::vec2 scale, glm::vec2 pos) {}

	void setAngle(float angle);
	void setPos(glm::vec2 pos);
	void setScale(glm::vec2 scale);
	void setCenter(glm::vec2 center);
	void incrScale(glm::vec2 scale);
};

