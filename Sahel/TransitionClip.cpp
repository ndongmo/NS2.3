/*!
* \file TransitionClip.cpp
* \brief Implementation of TransitionClip.
*/

#include "TransitionClip.h"

void TransitionClip::addSubMove(
	uint16_t moveIndex,
	int16_t trackId,
	const MoveChange& m,
	float duration,
	float backDuration,
	float startTime,
	float startBackTime)
{
	if (moveIndex < m_moves.size()) {
		m_moves[moveIndex].setTrack(trackId, m, duration, backDuration, startTime, startBackTime);
	}
}

void TransitionClip::deleteSubMove(uint16_t moveIndex, int16_t trackId)
{
	if (moveIndex < m_moves.size()) {
		m_moves[moveIndex].removeTrack(trackId);
	}
}
