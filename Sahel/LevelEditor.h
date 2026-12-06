/*!
* \file LevelEditor.h
* \brief Level editor.
* \author Ndongmo Silatsa Fabrice
* \date 23-10-2026
* \version 2.0
*/

#pragma once

#include "AbstractEditor.h"
#include "Level.h"
#include <glm/glm.hpp>

class Level;
class EditorGui;
class ITransform;
class TileRenderer;
class LightRenderer;
class EntityRenderer;

class LevelEditor : public AbstractEditor
{
public:
	LevelEditor(EditorGui& parent);

	virtual bool create(const std::string& path, unsigned int type) override;
	virtual void update() override;
	virtual void onDraw() override;

	virtual std::string getName() const override;
	virtual bool load(const std::string& path) override;
	virtual bool save() override;

	virtual void draw(TileRenderer& tileRenderer, const glm::vec4& box) override;
	virtual void draw(LightRenderer& lightRenderer, const glm::vec4& box) override;
	virtual void draw(EntityRenderer& entityRenderer, const glm::vec4& box) override;
	virtual void drawDebug(TileRenderer& tileRenderer, const glm::vec4& box) override;
	virtual void drawDebug(LightRenderer& lightRenderer, const glm::vec4& box) override;
	virtual void drawDebug(EntityRenderer& entityRenderer, const glm::vec4& box) override;

	virtual void simulate(float deltaTime) override;
	virtual void startSimulation() override;
	virtual void stopSimulation() override;
	virtual bool needSimulation() const override { return true; }
	virtual void toolChanged() override;
	virtual glm::vec3 getAmbient() { return m_level.m_weather.m_ambient; }
	virtual void getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle) override;

	virtual void select(glm::vec2 point) override;
	virtual void move(glm::vec2 point) override;
	virtual void drag(glm::vec2 delta, glm::vec2 point) override;
	virtual void dragOver(glm::vec2 point) override;
	virtual void action(glm::vec2 point) override;

private:
	char m_buffer[256] = "";
	int m_selectedTypeIndex = -1;
	int m_selectedObjectIndex = -1;

	IComponent* m_selectedObject = nullptr;

	Level m_level;

	template <typename T>
	bool isSelectedTypeOf() {
		return m_selectedObject != nullptr && dynamic_cast<T*>(m_selectedObject) != nullptr;
	}
};