#include "AnimClip.h"
#include <algorithm>
#include <cmath>
#include <utility>

void StepData::setTrack(int16_t id, const MoveChange& tgt, float dur, float backDur, float start, float startBack)
{
	if (TrackData* existing = findTrack(id)) {
		*existing = { id, start, startBack, dur, backDur, tgt };
	}
	else {
		tracks.push_back({ id, start, startBack, dur, backDur, tgt });
	}
	recalcDurations();
}

void StepData::removeTrack(int16_t id)
{
	tracks.erase(
		std::remove_if(tracks.begin(), tracks.end(), [id](const TrackData& t) { return t.id == id; }),
		tracks.end());
	recalcDurations();
}

void StepData::recalcDurations()
{
	duration = 0.0f;
	backDuration = 0.0f;
	for (const auto& t : tracks) {
		duration = std::fmaxf(duration, t.startTime + t.duration);
		backDuration = std::fmaxf(backDuration, t.startBackTime + t.backDuration);
	}
}

void StepData::setDuration(float dur)
{
	duration = dur;
	for (auto& t : tracks) {
		t.duration = dur - t.startTime;
	}
}

void StepData::setBackDuration(float backDur)
{
	backDuration = backDur;
	for (auto& t : tracks) {
		t.backDuration = backDur - t.startBackTime;
	}
}

const TrackData* StepData::findTrack(int16_t id) const
{
	for (const auto& t : tracks) {
		if (t.id == id) return &t;
	}
	return nullptr;
}

TrackData* StepData::findTrack(int16_t id)
{
	for (auto& t : tracks) {
		if (t.id == id) return &t;
	}
	return nullptr;
}

int16_t StepData::getTrackIndex(const TrackData* track) const
{
	for (size_t i = 0; i < tracks.size(); ++i) {
		if (&tracks[i] == track) {
			return static_cast<int16_t>(i);
		}
	}
	return -1;
}

void AnimClip::init()
{
	m_back = false;
	m_alternate = false;
	m_repeat = 0;
	m_moves.clear();
}

void AnimClip::addMove()
{
	m_moves.emplace_back();
}

void AnimClip::deleteMove(uint16_t moveIndex)
{
	if (moveIndex < m_moves.size()) {
		m_moves[moveIndex] = std::move(m_moves.back());
		m_moves.pop_back();
	}
}

bool AnimClip::isBack() const { return m_back; }
bool AnimClip::isAlternate() const { return m_alternate; }
int AnimClip::getRepeat() const { return m_repeat; }
size_t AnimClip::countMoves() const { return m_moves.size(); }
std::vector<StepData>& AnimClip::getMoves() { return m_moves; }
const std::vector<StepData>& AnimClip::getMoves() const { return m_moves; }
