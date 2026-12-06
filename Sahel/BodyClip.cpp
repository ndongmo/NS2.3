/*!
* \file BodyClip.cpp
* \brief Implementation of BodyClip.
*/

#include "BodyClip.h"

void BodyClip::setMove(
	unsigned int index,
	bool circular,
	bool oriented,
	float duration,
	float backDuration,
	float startTime,
	float startBackTime,
	const MoveChange& target)
{
	if (index < m_moves.size()) {
		m_moves[index].circular = circular;
		m_moves[index].oriented = oriented;
		m_moves[index].setTrack(0, target, duration, backDuration, startTime, startBackTime);
	}
}
