/*!
* \file PartAnimEditor.h
* \brief Part animation editor.
* \author Ndongmo Silatsa Fabrice
* \date 01-12-2026
* \version 2.0
*/

#pragma once

#include "AbstractEditor.h"
#include "PartAnimator.h"
#include "PartClip.h"
#include "Body.h"
#include <glm/glm.hpp>

class EditorGui;
class TileRenderer;
class EntityRenderer;

class PartAnimEditor : public AbstractEditor
{
public:
	PartAnimEditor(EditorGui& parent);

	virtual bool create(const std::string& path, unsigned int type) override;
	virtual void update() override;
	virtual void onDraw() override;
	virtual std::string getName() const override;
	virtual bool load(const std::string& path) override;
	virtual bool save() override;
	virtual void draw(EntityRenderer& renderer, const glm::vec4& box) override;
	virtual void drawDebug(TileRenderer& renderer, const glm::vec4& box) override;
	virtual void drawDebug(EntityRenderer& renderer, const glm::vec4& box) override;

	virtual void simulate(float deltaTime) override;
	virtual void startSimulation() override;
	virtual void stopSimulation() override;
	virtual bool needSimulation() const override { return true; }
	virtual void getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle) override;

	virtual void select(glm::vec2 point) override;
	virtual void drag(glm::vec2 delta, glm::vec2 point) override;

private:
	void setSelectedStep(int index);
	void setSelectedTrack(int index);

	int m_selectedStepIndex = -1;	// selected step index
	int m_selectedTrackIndex = -1;	// selected track index
	int m_selectedJointIndex = -1;	// selected joint index
	int m_selectedPartIndex = -1;	// selected part index

	Body m_body;
	PartClip m_clip;
	PartAnimator m_animator;
};