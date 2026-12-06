/*!
* \file TransitionAnimator.cpp
* \brief Implementation of TransitionAnimator.
*/

#include "TransitionAnimator.h"
#include "ITransform.h"

void TransitionAnimator::resetBody(ITransform* obj)
{
	resetTargetBase(obj, true);
}

void TransitionAnimator::applyAll(ITransform* obj)
{
	applyAllBase(obj, true);
}

void TransitionAnimator::apply(ITransform* obj, uint16_t target)
{
	applyBase(obj, m_currentMove, target, true);
}

void TransitionAnimator::apply(ITransform* obj, int current, uint16_t target)
{
	applyBase(obj, current, target, true);
}

void TransitionAnimator::update(ITransform* obj, float deltaTime)
{
	updateSequence(obj, deltaTime, true);
}

Animator::ApplyFn TransitionAnimator::getApplier() const
{
	return &TransitionAnimator::applyDelta;
}

void TransitionAnimator::applyDelta(
	void* target, const Animator&, const StepData&, const TrackData&, const MoveChange& delta, bool)
{
	static_cast<ITransform*>(target)->apply(delta);
}
