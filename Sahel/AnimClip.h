/*!
* \file AnimClip.h
* \brief Shared, immutable animation asset data.
*/

#pragma once

#include "IComponent.h"
#include "MoveChange.h"
#include <cstdint>
#include <vector>

class ObjectLoader;
class ObjectSaver;

struct TrackData
{
	int16_t id = -1;
	float startTime = 0.0f;
	float startBackTime = 0.0f;
	float duration = 0.0f;
	float backDuration = 0.0f;
	MoveChange target = {};
};

struct StepData
{
	bool back = false;
	bool circular = false;
	bool oriented = false;
	int repeat = 0;
	float duration = 0.0f;
	float backDuration = 0.0f;
	std::vector<TrackData> tracks;

	void setTrack(int16_t id, const MoveChange& target, float dur, float backDur, float start, float startBack);
	void removeTrack(int16_t id);
	void recalcDurations();
	void setDuration(float dur);
	void setBackDuration(float backDur);
	const TrackData* findTrack(int16_t id) const;
	TrackData* findTrack(int16_t id);
	int16_t getTrackIndex(const TrackData* track) const;
};

class AnimClip : public IComponent
{
	friend ObjectLoader;
	friend ObjectSaver;
public:
	virtual ~AnimClip() = default;

	virtual void init();
	void addMove();
	void deleteMove(uint16_t moveIndex);

	bool isBack() const;
	bool isAlternate() const;
	int getRepeat() const;
	size_t countMoves() const;
	std::vector<StepData>& getMoves();
	const std::vector<StepData>& getMoves() const;

protected:
	bool m_back = false;
	bool m_alternate = false;
	int m_repeat = 0;
	std::vector<StepData> m_moves;
};
