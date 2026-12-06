/*!
* \file PartAnimator.h
* \brief Per-entity skeletal/body-part animation controller.
*/

#pragma once

#include "Animator.h"
#include "PartClip.h"

class Body;
class PartAnimEditor;

class PartAnimator : public Animator
{
	friend PartAnimEditor;

public:
	void setClip(const AnimClip* clip) override;
	void reset() override;
	void resetBody(Body& body);
	void applyAll(Body& body);
	void apply(Body& body, uint16_t target);
	void apply(Body& body, int current, uint16_t target);
	void interrupt() override;
	void update(Body& body, float deltaTime, bool next = true);

	void startFrom(unsigned int start);
	bool startIMove(unsigned int moveIndex, bool back);
	void setRightHanded(Body* body, bool rightHanded);

	bool isBlocking() const;
	bool isRightHanded() const;

protected:
	void end() override;
	ApplyFn getApplier() const override;

private:
	void applyJoint(Body& body, uint16_t moveIndex, uint16_t jointIndex);
	void launchBackRollback(bool skipBackMoves);
	static void applyDelta(
		void* target,
		const Animator& animator,
		const StepData& step,
		const TrackData& track,
		const MoveChange& delta,
		bool direct);

	bool m_rightHanded = true;
	bool m_imoves = false;
	bool m_rollingBack = false;
	unsigned int m_lastMove = 0;
	StepData m_rollbackStep;
	StepState m_rollbackState;
};
