/*!
* \file PartClip.cpp
* \brief Implementation of PartClip.
*/

#include "PartClip.h"

void PartClip::init()
{
	AnimClip::init();
	m_rightAnim = true;
	m_blocking = false;
	m_backDuration = 0.0f;
	m_bodyType = BodyType::BODY_TILE;
}

void PartClip::addMoveJoint(
	uint16_t moveIndex,
	uint16_t jointIndex,
	const MoveChange& m,
	float duration,
	float backDuration,
	float startTime,
	float startBackTime)
{
	if (moveIndex < m_moves.size()) {
		m_moves[moveIndex].setTrack(
			static_cast<int16_t>(jointIndex), m, duration, backDuration, startTime, startBackTime);
	}
}

void PartClip::deleteMoveJoint(uint16_t moveIndex, uint16_t jointIndex)
{
	if (moveIndex < m_moves.size()) {
		m_moves[moveIndex].removeTrack(static_cast<int16_t>(jointIndex));
	}
}

bool PartClip::isBlocking() const { return m_blocking; }
bool PartClip::isRightAnim() const { return m_rightAnim; }
float PartClip::getBackDuration() const { return m_backDuration; }
BodyType PartClip::getBodyType() const { return m_bodyType; }

void PartClip::setBackDuration(float duration)
{
	m_backDuration = duration;
}

void PartClip::setAllDuration(float duration)
{
	m_backDuration = m_back ? (duration * 0.5f) : 0.0f;
	const float stepDur = m_back ? m_backDuration : duration;

	for (auto& step : m_moves) {
		step.duration = stepDur;
		step.backDuration = m_back ? m_backDuration : 0.0f;
		for (auto& tr : step.tracks) {
			tr.duration = step.duration;
			tr.backDuration = step.backDuration;
		}
	}
}
