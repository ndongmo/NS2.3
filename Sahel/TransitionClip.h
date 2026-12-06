// TransitionClip.h
#pragma once
#include "AnimClip.h"

class TransitionEditor;

class TransitionClip : public AnimClip
{
	friend TransitionEditor;

public:

	void addSubMove(
		uint16_t moveIndex,
		int16_t trackId,
		const MoveChange& m,
		float duration,
		float backDuration,
		float startTime,
		float startBackTime);
	void deleteSubMove(uint16_t moveIndex, int16_t trackId);
};
