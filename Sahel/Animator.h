/*!
* \file Animator.h
* \brief Per-entity animation playback controller.
*/

#pragma once

#include "AnimClip.h"
#include <cstdint>
#include <vector>

class PartAnimEditor;

struct StepState
{
	bool running = false;
	bool forward = true;
	int direction = 1;
	int currentRepeat = 0;
	float elapsedTime = 0.0f;
	std::vector<MoveChange> appliedDeltas;
};

class Animator
{
	friend PartAnimEditor;

public:
	using ApplyFn = void(*)(
		void* target,
		const Animator& animator,
		const StepData& step,
		const TrackData& track,
		const MoveChange& delta,
		bool direct);

	virtual ~Animator() = default;

	virtual void setClip(const AnimClip* clip);
	const AnimClip* getClip() const;

	virtual void reset();
	virtual void start(bool inv = false);
	virtual void interrupt();
	virtual void changeDirection();

	bool isRunning() const;
	bool isForward() const;
	uint16_t getCurrentMoveIndex() const;

protected:
	void resetTargetBase(void* target, bool direct = true);
	void applyAllBase(void* target, bool direct = true);
	void applyBase(void* target, int startMove, uint16_t endMove, bool direct = true);
	void updateSequence(void* target, float deltaTime, bool autoResetOnBackEnd = true);
	void stepStepData(
		void* target,
		const StepData& step,
		StepState& st,
		float deltaTime,
		ApplyFn applier,
		bool autoResetOnBackEnd);

	virtual ApplyFn getApplier() const = 0;
	virtual void end();

	const AnimClip* m_clip = nullptr;
	bool m_running = false;
	bool m_forward = true;
	int m_direction = 1;
	int m_currentRepeat = 0;
	uint16_t m_currentMove = 0;
	std::vector<StepState> m_states;

private:
	void addStep(AnimClip& clip);
	void removeStep(AnimClip& clip, void* target, size_t moveIndex);
	void addTrack(AnimClip& clip, size_t moveIndex, int16_t trackId);
	void removeTrack(AnimClip& clip, void* target, size_t moveIndex, int16_t trackId);

	void startStep(size_t index);
	float computeProgress(float now, float start, float dur) const;
	void revertStepDeltas(void* target, const StepData& step, StepState& st, ApplyFn applier, bool direct);
};
