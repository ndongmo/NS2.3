// BodyAnimator.h
#pragma once
#include "Animator.h"
#include "BodyClip.h"

class Entity;

class BodyAnimator : public Animator
{
public:
	void resetBody(Entity* entity);
	void applyAll(Entity* entity);
	void apply(Entity* entity, uint16_t target);
	void apply(Entity* entity, int current, uint16_t target);
	void update(Entity* entity, float deltaTime);

protected:
	ApplyFn getApplier() const override;

private:
	static void applyDelta(
		void* target, const Animator&, const StepData& step, const TrackData& track, const MoveChange& delta, bool direct);
};
