/*!
* \file PartAnimator.cpp
* \brief Implementation of PartAnimator.
*/

#include "PartAnimator.h"
#include "Body.h"

void PartAnimator::setClip(const AnimClip* clip)
{
	Animator::setClip(clip);
	m_imoves = false;
	m_rollingBack = false;
	m_lastMove = 0;
	m_rollbackStep = StepData{};
	m_rollbackState = StepState{};
}

void PartAnimator::reset()
{
	Animator::reset();
	m_imoves = false;
	m_rollingBack = false;
	m_lastMove = 0;
	m_rollbackStep = StepData{};
	m_rollbackState = StepState{};
}

void PartAnimator::resetBody(Body& body)
{
	resetTargetBase(&body, true);
}

void PartAnimator::applyAll(Body& body)
{
	applyAllBase(&body, true);
}

void PartAnimator::apply(Body& body, uint16_t target)
{
	apply(body, m_currentMove, target);
}

void PartAnimator::apply(Body& body, int current, uint16_t target)
{
	if (!m_clip || m_running || m_states.size() <= target) return;

	const auto applier = getApplier();
	const auto& moves = m_clip->getMoves();

	if (current < target) {
		m_currentMove = target;
		for (size_t i = current; i <= target; ++i) {
			if (m_states[i].forward && !moves[i].back) {
				for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
					MoveChange delta = moves[i].tracks[t].target * static_cast<float>(m_direction);
					m_states[i].appliedDeltas[t] = delta;
					applier(&body, *this, moves[i], moves[i].tracks[t], delta, true);
				}
				m_states[i].forward = false;
			}
			else if (moves[i].back) {
				for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
					MoveChange& applied = m_states[i].appliedDeltas[t];
					if (!applied.isNull()) {
						applied.negate();
						applier(&body, *this, moves[i], moves[i].tracks[t], applied, true);
						applied.reset();
					}
				}
				m_states[i].forward = true;
			}
		}
	}
	else if (current > target) {
		m_currentMove = target;
		for (size_t i = current; i > target; --i) {
			if (m_states.size() > i && !m_states[i].forward) {
				for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
					MoveChange& applied = m_states[i].appliedDeltas[t];
					if (!applied.isNull()) {
						applied.negate();
						applier(&body, *this, moves[i], moves[i].tracks[t], applied, true);
						applied.reset();
					}
				}
				m_states[i].forward = true;
			}
		}
	}
	else if (m_states[current].forward) {
		m_currentMove = target;
		for (size_t t = 0; t < moves[current].tracks.size(); ++t) {
			MoveChange delta = moves[current].tracks[t].target * static_cast<float>(m_direction);
			m_states[current].appliedDeltas[t] = delta;
			applier(&body, *this, moves[current], moves[current].tracks[t], delta, true);
		}
		m_states[current].forward = false;
	}

	if (m_states[target].forward) {
		for (size_t t = 0; t < moves[target].tracks.size(); ++t) {
			MoveChange delta = moves[target].tracks[t].target * static_cast<float>(m_direction);
			m_states[target].appliedDeltas[t] = delta;
			applier(&body, *this, moves[target], moves[target].tracks[t], delta, true);
		}
		m_states[target].forward = false;
	}
}

void PartAnimator::applyJoint(Body& body, uint16_t moveIndex, uint16_t jointIndex)
{
	if (!m_clip || m_running || moveIndex >= m_states.size()) return;

	const StepData& step = m_clip->getMoves()[moveIndex];
	const TrackData* track = step.findTrack(static_cast<int16_t>(jointIndex));
	if (!track) return;

	auto& appliedList = m_states[moveIndex].appliedDeltas;
	if (appliedList.size() < step.tracks.size()) {
		appliedList.resize(step.tracks.size());
	}

	const size_t t = static_cast<size_t>(track - step.tracks.data());
	MoveChange desired = track->target * static_cast<float>(m_direction);
	MoveChange delta = appliedList[t];
	delta.negate();
	delta += desired;

	if (!delta.isNull()) {
		appliedList[t] = desired;
		getApplier()(&body, *this, step, *track, delta, true);
	}
}


void PartAnimator::launchBackRollback(bool skipBackMoves)
{
	if (!m_clip) return;
	const auto* partClip = static_cast<const PartClip*>(m_clip);
	const auto& moves = m_clip->getMoves();

	m_rollbackStep = StepData{};
	m_rollbackStep.backDuration = partClip->getBackDuration();
	m_rollbackState = StepState{};

	for (unsigned int i = m_lastMove; i < moves.size() && i <= m_currentMove; ++i) {
		if (!skipBackMoves || !moves[i].back) {
			for (size_t t = 0; t < moves[i].tracks.size(); ++t) {
				MoveChange& applied = m_states[i].appliedDeltas[t];
				if (!applied.isNull()) {
					const int16_t id = moves[i].tracks[t].id;
					if (TrackData* existing = m_rollbackStep.findTrack(id)) {
						existing->target += applied;
					}
					else {
						m_rollbackStep.setTrack(
							id, applied, partClip->getBackDuration(), partClip->getBackDuration(), 0.0f, 0.0f);
					}
					applied.reset();
				}
			}
			m_states[i].running = false;
			m_states[i].forward = true;
			m_states[i].elapsedTime = 0.0f;
		}
	}

	m_forward = false;
	m_lastMove = 0;
	m_rollingBack = !m_rollbackStep.tracks.empty();

	if (m_rollingBack) {
		m_rollbackState.running = true;
		m_rollbackState.forward = false;
		m_rollbackState.direction = -1;
		m_rollbackState.appliedDeltas.resize(m_rollbackStep.tracks.size());
		for (size_t t = 0; t < m_rollbackStep.tracks.size(); ++t) {
			m_rollbackState.appliedDeltas[t] = m_rollbackStep.tracks[t].target;
		}
	}
	else {
		end();
	}
}


void PartAnimator::interrupt()
{
	if (m_running && m_forward) {
		launchBackRollback(false);
	}
}

void PartAnimator::startFrom(unsigned int start)
{
	if (!m_clip || m_running || m_states.empty()) return;

	while (start < m_states.size() - 1 && !m_states[start].forward) {
		++start;
	}

	if (m_states[start].forward) {
		m_running = true;
		m_lastMove = start;
		m_currentMove = static_cast<uint16_t>(start);
		m_states[m_currentMove].running = true;
		m_states[m_currentMove].forward = true;
		m_states[m_currentMove].elapsedTime = 0.0f;
		m_states[m_currentMove].direction = m_direction;
	}
}

bool PartAnimator::startIMove(unsigned int moveIndex, bool back)
{
	if (!m_clip || m_running || moveIndex >= m_states.size()) return false;

	if (m_states[moveIndex].forward ^ back) {
		m_running = true;
		m_imoves = true;
		m_currentMove = static_cast<uint16_t>(moveIndex);

		StepState& st = m_states[m_currentMove];
		st.running = true;
		st.elapsedTime = 0.0f;
		if (back) {
			st.forward = false;
			st.direction = -m_direction;
		}
		else {
			st.forward = true;
			st.direction = m_direction;
		}
	}
	return m_running;
}

void PartAnimator::setRightHanded(Body* body, bool rightHanded)
{
	if (m_running) return;
	m_rightHanded = rightHanded;
	if (body) {
		apply(*body, 0U);
	}
}

bool PartAnimator::isBlocking() const
{
	const auto* partClip = static_cast<const PartClip*>(m_clip);
	return partClip && partClip->isBlocking();
}

bool PartAnimator::isRightHanded() const
{
	return m_rightHanded;
}

void PartAnimator::end()
{
	m_imoves = false;
	m_rollingBack = false;
	Animator::end();
}

void PartAnimator::update(Body& body, float deltaTime, bool next)
{
	if (!m_clip || !m_running) return;

	const auto& moves = m_clip->getMoves();
	const auto applier = getApplier();

	if (m_rollingBack) {
		stepStepData(&body, m_rollbackStep, m_rollbackState, deltaTime, applier, true);
		if (!m_rollbackState.running) {
			m_rollingBack = false;
			end();
		}
		return;
	}

	if (m_forward) {
		if (m_states[m_currentMove].running) {
			updateSequence(&body, deltaTime, true);
		}
		else if (m_imoves) {
			m_running = false;
			m_imoves = false;
		}
		else if (m_currentMove < moves.size() - 1 && next) {
			++m_currentMove;
			m_states[m_currentMove].running = true;
			m_states[m_currentMove].forward = true;
			m_states[m_currentMove].elapsedTime = 0.0f;
			m_states[m_currentMove].direction = m_direction;
			updateSequence(&body, deltaTime, true);
		}
		else if (m_clip->isBack()) {
			launchBackRollback(true);
		}
		else {
			while (m_currentMove > 0 && m_states[m_currentMove].forward) {
				--m_currentMove;
			}
			if (m_currentMove <= 0 && m_states[m_currentMove].forward) {
				end();
			}
			else {
				m_forward = false;
				m_running = false;
				if (m_clip->isAlternate()) {
					changeDirection();
				}
			}
		}
	}
}

Animator::ApplyFn PartAnimator::getApplier() const
{
	return &PartAnimator::applyDelta;
}

void PartAnimator::applyDelta(
	void* target, const Animator& animator, const StepData&, const TrackData& track, const MoveChange& delta, bool)
{
	Body* body = static_cast<Body*>(target);
	const auto& partAnim = static_cast<const PartAnimator&>(animator);
	const auto* partClip = static_cast<const PartClip*>(partAnim.getClip());

	uint16_t jointId = static_cast<uint16_t>(track.id);
	MoveChange adjusted = delta;
	int opposite = body->getOppositeJoint(jointId);

	if (partClip && partClip->isRightAnim() != partAnim.isRightHanded() && opposite >= 0) {
		jointId = static_cast<uint16_t>(opposite);
		adjusted.pos.y *= -1.0f;
		adjusted.angle *= -1.0f;
	}

	body->move(jointId, adjusted);
}
