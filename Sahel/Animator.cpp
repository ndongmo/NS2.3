/*!
* \file Animator.cpp
* \brief Implementation of Animator.
*/

#include "Animator.h"
#include <cmath>

void Animator::setClip(const AnimClip* clip)
{
	m_clip = clip;
	m_states.clear();
	if (m_clip) {
		const auto& moves = m_clip->getMoves();
		m_states.resize(moves.size());
		for (size_t i = 0; i < moves.size(); ++i) {
			m_states[i].appliedDeltas.resize(moves[i].tracks.size());
		}
	}
	reset();
}

const AnimClip* Animator::getClip() const
{
	return m_clip;
}

void Animator::reset()
{
	m_running = false;
	m_forward = true;
	m_direction = 1;
	m_currentMove = 0;
	m_currentRepeat = 0;

	for (auto& st : m_states) {
		st.running = false;
		st.forward = true;
		st.direction = 1;
		st.currentRepeat = 0;
		st.elapsedTime = 0.0f;
		for (auto& d : st.appliedDeltas) {
			d.reset();
		}
	}
}

void Animator::resetTargetBase(void* target, bool direct)
{
	if (!m_clip) return;
	const auto applier = getApplier();
	const auto& moves = m_clip->getMoves();

	for (int i = static_cast<int>(moves.size()) - 1; i >= 0; --i) {
		revertStepDeltas(target, moves[i], m_states[i], applier, direct);
	}
	reset();
}

void Animator::applyAllBase(void* target, bool direct)
{
	if (!m_clip || m_running || !m_forward) return;
	const auto applier = getApplier();
	const auto& moves = m_clip->getMoves();

	for (size_t i = 0; i < moves.size(); ++i) {
		for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
			MoveChange delta = moves[i].tracks[t].target * static_cast<float>(m_direction);
			m_states[i].appliedDeltas[t] = delta;
			applier(target, *this, moves[i], moves[i].tracks[t], delta, direct);
		}
		m_states[i].forward = false;
	}
	m_forward = false;
}

void Animator::applyBase(void* target, int startMove, uint16_t endMove, bool direct)
{
	if (!m_clip || m_running || m_states.size() <= endMove) return;

	const auto applier = getApplier();
	const auto& moves = m_clip->getMoves();

	if (startMove < endMove) {
		m_currentMove = endMove;
		for (size_t i = startMove; i <= endMove; ++i) {
			if (m_states[i].forward) {
				for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
					MoveChange delta = moves[i].tracks[t].target * static_cast<float>(m_direction);
					m_states[i].appliedDeltas[t] = delta;
					applier(target, *this, moves[i], moves[i].tracks[t], delta, direct);
				}
				m_states[i].forward = false;
			}
		}
	}
	else if (startMove > endMove) {
		m_currentMove = endMove;
		for (size_t i = startMove; i > endMove; --i) {
			if (m_states.size() > i && !m_states[i].forward) {
				revertStepDeltas(target, moves[i], m_states[i], applier, direct);
				m_states[i].forward = true;
			}
		}
	}
	else if (m_states[startMove].forward) {
		m_currentMove = endMove;
		for (size_t t = 0; t < moves[startMove].tracks.size(); ++t) {
			MoveChange delta = moves[startMove].tracks[t].target * static_cast<float>(m_direction);
			m_states[startMove].appliedDeltas[t] = delta;
			applier(target, *this, moves[startMove], moves[startMove].tracks[t], delta, direct);
		}
		m_states[startMove].forward = false;
	}
}

void Animator::start(bool inv)
{
	if (!m_clip || m_running || m_states.empty()) return;

	while (m_currentMove < m_states.size() - 1 && !m_states[m_currentMove].forward) {
		++m_currentMove;
	}

	if (m_states[m_currentMove].forward) {
		if (inv) changeDirection();
		m_running = true;
		startStep(m_currentMove);
	}
}

void Animator::startStep(size_t index)
{
	StepState& st = m_states[index];
	st.running = true;
	st.forward = true;
	st.elapsedTime = 0.0f;
	st.currentRepeat = 0;
	st.direction = m_direction;
}

void Animator::interrupt()
{
	m_running = false;
}

void Animator::changeDirection()
{
	m_direction *= -1;
	for (auto& st : m_states) {
		st.direction *= -1;
	}
}

void Animator::end()
{
	m_currentMove = 0;
	m_forward = true;
	m_running = false;

	if (!m_clip) return;

	if (m_clip->isAlternate()) {
		changeDirection();
	}

	const int repeat = m_clip->getRepeat();
	if (repeat > 0 && m_currentRepeat < repeat) {
		++m_currentRepeat;
		start();
	}
	else if (repeat < 0) {
		start();
	}
	else {
		m_currentRepeat = 0;
	}
}

void Animator::addStep(AnimClip& clip)
{
	if (&clip != m_clip) return;

	clip.getMoves().emplace_back();
	m_states.emplace_back();
}

void Animator::removeStep(AnimClip& clip, void* target, size_t moveIndex)
{
	if (&clip != m_clip) return;

	auto& moves = clip.getMoves();
	if (moveIndex >= moves.size()) return;

	// Revert any currently applied deltas for this step on target before deleting
	if (target && moveIndex < m_states.size()) {
		const auto applier = getApplier();
		if (applier) {
			revertStepDeltas(target, moves[moveIndex], m_states[moveIndex], applier, true);
		}
	}

	moves.erase(moves.begin() + static_cast<ptrdiff_t>(moveIndex));
	if (moveIndex < m_states.size()) {
		m_states.erase(m_states.begin() + static_cast<ptrdiff_t>(moveIndex));
	}

	if (m_states.empty()) {
		m_currentMove = 0;
	}
	else if (m_currentMove >= m_states.size()) {
		m_currentMove = static_cast<uint16_t>(m_states.size() - 1);
	}
	else if (m_currentMove > moveIndex) {
		--m_currentMove;
	}
}

void Animator::addTrack(AnimClip& clip, size_t moveIndex, int16_t trackId)
{
	if (&clip != m_clip) return;

	auto& moves = clip.getMoves();
	if (moveIndex >= moves.size()) return;

	TrackData track;
	track.id = trackId;
	moves[moveIndex].tracks.push_back(track);
	m_states[moveIndex].appliedDeltas.emplace_back();
}

void Animator::removeTrack(AnimClip& clip, void* target, size_t moveIndex, int16_t trackId)
{
	if (&clip != m_clip) return;

	auto& moves = clip.getMoves();
	if (moveIndex >= moves.size()) return;

	StepData& step = moves[moveIndex];
	const TrackData* existing = step.findTrack(trackId);
	if (!existing) return;

	const size_t trackIndex = static_cast<size_t>(existing - step.tracks.data());

	// Revert this track's currently applied delta on target before deleting
	if (target && moveIndex < m_states.size() && trackIndex < m_states[moveIndex].appliedDeltas.size()) {
		MoveChange& applied = m_states[moveIndex].appliedDeltas[trackIndex];
		if (!applied.isNull()) {
			const auto applier = getApplier();
			if (applier) {
				applied.negate();
				applier(target, *this, step, *existing, applied, true);
			}
			applied.reset();
		}
	}

	step.tracks.erase(step.tracks.begin() + static_cast<ptrdiff_t>(trackIndex));
	if (moveIndex < m_states.size() && trackIndex < m_states[moveIndex].appliedDeltas.size()) {
		m_states[moveIndex].appliedDeltas.erase(
			m_states[moveIndex].appliedDeltas.begin() + static_cast<ptrdiff_t>(trackIndex));
	}
}

float Animator::computeProgress(float now, float start, float dur) const
{
	if (now <= start) return 0.0f;
	if (dur <= 0.0f)  return 1.0f;
	return std::fmin((now - start) / dur, 1.0f);
}

void Animator::stepStepData(
	void* target,
	const StepData& step,
	StepState& st,
	float deltaTime,
	ApplyFn applier,
	bool autoResetOnBackEnd)
{
	if (!st.running) return;

	st.elapsedTime += deltaTime;

	for (size_t t = 0; t < step.tracks.size(); ++t) {
		const TrackData& tr = step.tracks[t];
		const float dur = st.forward ? tr.duration : tr.backDuration;
		const float start = st.forward ? tr.startTime : tr.startBackTime;

		if (st.elapsedTime < start && st.appliedDeltas[t].isNull()) continue;

		const float progress = computeProgress(st.elapsedTime, start, dur);
		const float signedProgress = st.forward
			? (progress * static_cast<float>(st.direction))
			: ((1.0f - progress) * static_cast<float>(-st.direction));

		MoveChange desired = tr.target * signedProgress;
		MoveChange delta = st.appliedDeltas[t];
		delta.negate();
		delta += desired;

		if (!delta.isNull()) {
			st.appliedDeltas[t] = desired;
			applier(target, *this, step, tr, delta, false);
		}
	}

	const float phaseDur = st.forward ? step.duration : step.backDuration;
	if (st.elapsedTime >= phaseDur) {
		if (st.forward) {
			if (step.back) {
				st.direction *= -1;
				st.forward = false;
				st.elapsedTime = 0.0f;
			}
			else if ((step.repeat > 0 && st.currentRepeat < step.repeat) || step.repeat < 0) {
				if (step.repeat > 0) ++st.currentRepeat;
				st.elapsedTime = 0.0f;
				revertStepDeltas(target, step, st, applier, false);
			}
			else {
				st.currentRepeat = 0;
				st.running = false;
				st.forward = false;
				st.elapsedTime = 0.0f;
			}
		}
		else {
			if (autoResetOnBackEnd) {
				revertStepDeltas(target, step, st, applier, false);
			}
			st.direction *= -1;
			st.forward = true;
			st.elapsedTime = 0.0f;

			if ((step.repeat > 0 && st.currentRepeat < step.repeat) || step.repeat < 0) {
				if (step.repeat > 0) ++st.currentRepeat;
			}
			else {
				st.currentRepeat = 0;
				st.running = false;
			}
		}
	}
}

void Animator::updateSequence(void* target, float deltaTime, bool autoResetOnBackEnd)
{
	if (!m_clip || !m_running) return;

	const auto applier = getApplier();
	const auto& moves = m_clip->getMoves();

	if (m_forward) {
		if (m_states[m_currentMove].running) {
			stepStepData(target, moves[m_currentMove], m_states[m_currentMove], deltaTime, applier, autoResetOnBackEnd);
		}
		else if (m_currentMove < moves.size() - 1) {
			++m_currentMove;
			startStep(m_currentMove);
			stepStepData(target, moves[m_currentMove], m_states[m_currentMove], deltaTime, applier, autoResetOnBackEnd);
		}
		else if (m_clip->isBack()) {
			m_currentMove = static_cast<uint16_t>(moves.size() - 1);
			m_forward = false;
		}
		else {
			end();
		}
	}
	else if (m_clip->isBack()) {
		if (m_states[m_currentMove].running) {
			stepStepData(target, moves[m_currentMove], m_states[m_currentMove], deltaTime, applier, autoResetOnBackEnd);
		}
		else if (m_currentMove > 0) {
			--m_currentMove;
			m_states[m_currentMove].running = true;
			m_states[m_currentMove].forward = false;
			m_states[m_currentMove].direction = -m_direction;
			m_states[m_currentMove].elapsedTime = 0.0f;
			stepStepData(target, moves[m_currentMove], m_states[m_currentMove], deltaTime, applier, autoResetOnBackEnd);
		}
		else {
			end();
		}
	}
}

void Animator::revertStepDeltas(void* target, const StepData& step, StepState& st, ApplyFn applier, bool direct)
{
	for (size_t t = 0; t < step.tracks.size(); ++t) {
		MoveChange& applied = st.appliedDeltas[t];
		if (!applied.isNull()) {
			applied.negate();
			applier(target, *this, step, step.tracks[t], applied, direct);
			applied.reset();
		}
	}
}

bool Animator::isRunning() const { return m_running; }
bool Animator::isForward() const { return m_forward; }
uint16_t Animator::getCurrentMoveIndex() const { return m_currentMove; }
