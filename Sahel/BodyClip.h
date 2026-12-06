// BodyClip.h
#pragma once
#include "AnimClip.h"

class BodyAnimEditor;

class BodyClip : public AnimClip
{
	friend BodyAnimEditor;

public:

	void setMove(
		unsigned int index,
		bool circular,
		bool oriented,
		float duration,
		float backDuration,
		float startTime,
		float startBackTime,
		const MoveChange& target);
};
