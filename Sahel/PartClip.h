// PartClip.h
#pragma once
#include "AnimClip.h"
#include "MathUtils.h"

class PartAnimEditor;
class ObjectLoader;
class ObjectSaver;

class PartClip : public AnimClip
{
	friend PartAnimEditor;
	friend ObjectLoader;
	friend ObjectSaver;

public:
	void init() override;
	void addMoveJoint(
		uint16_t moveIndex,
		uint16_t jointIndex,
		const MoveChange& m,
		float duration,
		float backDuration,
		float startTime,
		float startBackTime);
	void deleteMoveJoint(uint16_t moveIndex, uint16_t jointIndex);

	bool isBlocking() const;
	bool isRightAnim() const;
	float getBackDuration() const;
	BodyType getBodyType() const;

	void setBackDuration(float duration);
	void setAllDuration(float duration);

private:
	bool m_rightAnim = true;
	bool m_blocking = false;
	float m_backDuration = 0.0f;
	BodyType m_bodyType = BodyType::BODY_TILE;
};
