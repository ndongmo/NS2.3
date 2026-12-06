/*!
* \file BodyAnimator.cpp
* \brief Implementation of BodyAnimator.
*/

#include "BodyAnimator.h"
#include "Entity.h"
#include "MathUtils.h"

namespace
{
	void applyDirectTransform(Entity* entity, const MoveChange& mc)
	{
		Body& body = entity->getBody();
		if (mc.pos.x != 0.0f || mc.pos.y != 0.0f)
			body.incrPos(mc.pos);
		if (mc.scale.x != 0.0f || mc.scale.y != 0.0f)
			body.incrScale(mc.scale);
		if (!mc.isColorNull())
			body.incrColor((int16_t)mc.color.r, (int16_t)mc.color.g, (int16_t)mc.color.b, (int16_t)mc.color.a);
	}

	void updateOrientation(Entity* entity, bool oriented, const glm::vec2& point)
	{
		if (oriented && (point.x != 0.0f || point.y != 0.0f)) {
			const float angle = (MathUtils::calculateAngle(glm::normalize(point)) * RADTODEG) -
				entity->getBody().getAngle();
			entity->getBody().rotate(angle);
		}
	}
}

void BodyAnimator::resetBody(Entity* entity)
{
	resetTargetBase(entity, true);
}

void BodyAnimator::applyAll(Entity* entity)
{
	applyAllBase(entity, true);
}

void BodyAnimator::apply(Entity* entity, uint16_t target)
{
	applyBase(entity, m_currentMove, target, true);
}

void BodyAnimator::apply(Entity* entity, int current, uint16_t target)
{
	applyBase(entity, current, target, true);
}

void BodyAnimator::update(Entity* entity, float deltaTime)
{
	updateSequence(entity, deltaTime, false);
}

Animator::ApplyFn BodyAnimator::getApplier() const
{
	return &BodyAnimator::applyDelta;
}

void BodyAnimator::applyDelta(
	void* target, const Animator&, const StepData& step, const TrackData& track, const MoveChange& delta, bool direct)
{
	Entity* entity = static_cast<Entity*>(target);
	MoveChange stepDelta = delta;

	if (step.circular) {
		stepDelta.pos = MathUtils::rotatePointToMove(entity->getBody().getCenter(), track.target.pos, stepDelta.angle);
		direct ? applyDirectTransform(entity, stepDelta) : entity->addChange(stepDelta);
		updateOrientation(entity, step.oriented, stepDelta.pos);
	}
	else if (track.target.angle != 0.0f && !step.oriented) {
		stepDelta.pos = { 0.0f, 0.0f };
		direct ? applyDirectTransform(entity, stepDelta) : entity->addChange(stepDelta);
		entity->getBody().rotate(stepDelta.angle, track.target.pos);
	}
	else {
		direct ? applyDirectTransform(entity, stepDelta) : entity->addChange(stepDelta);
		updateOrientation(entity, step.oriented, stepDelta.pos);
	}
}
