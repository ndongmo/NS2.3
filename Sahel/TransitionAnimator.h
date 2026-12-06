// TransitionAnimator.h
#pragma once
#include "Animator.h"
#include "TransitionClip.h"

class ITransform;

class TransitionAnimator : public Animator
{
public:
	void resetBody(ITransform* obj);
	void applyAll(ITransform* obj);
	void apply(ITransform* obj, uint16_t target);
	void apply(ITransform* obj, int current, uint16_t target);
	void update(ITransform* obj, float deltaTime);

protected:
	ApplyFn getApplier() const override;

private:
	static void applyDelta(
		void* target, const Animator&, const StepData&, const TrackData&, const MoveChange& delta, bool);
};
