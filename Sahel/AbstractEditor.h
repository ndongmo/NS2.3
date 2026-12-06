/*!
* \file ObjectEditor.h
* \brief Object manager mother class for GUI editor.
* \author Ndongmo Silatsa Fabrice
* \date 16-06-2018
* \version 2.0
*/

#pragma once

#include <string>
#include <glm/glm.hpp>
#include <CoreTypes.h>

class IComponent;
class EditorGui;
class TileRenderer;
class LightRenderer;
class EntityRenderer;
class Shape2D;

namespace NS2 {
	class TileSheet;
}

class AbstractEditor
{
public:
	AbstractEditor(EditorGui& parent, IComponent& fileManager);
	virtual ~AbstractEditor();

	virtual bool create(const std::string& path, unsigned int type) = 0;
	virtual void update() = 0;
	virtual void onDraw() = 0;
	virtual std::string getName() const = 0;
	virtual bool load(const std::string& path) = 0;
	virtual bool save() = 0;
	bool remove();
	bool rename(const std::string& newPath);
	bool copy(const std::string& newPath);

	virtual void draw(TileRenderer& tileRenderer, const glm::vec4& box);
	virtual void draw(LightRenderer& lightRenderer, const glm::vec4& box);
	virtual void draw(EntityRenderer& entityRenderer, const glm::vec4& box);

	virtual void drawDebug(TileRenderer& tileRenderer, const glm::vec4& box);
	virtual void drawDebug(LightRenderer& lightRenderer, const glm::vec4& box);
	virtual void drawDebug(EntityRenderer& entityRenderer, const glm::vec4& box);

	virtual void simulate(float deltaTime) {}
	virtual void startSimulation() {}
	virtual void stopSimulation() {}
	virtual bool needSimulation() const { return false; }
	virtual void toolChanged() {}
	virtual glm::vec3 getAmbient() { return m_ambient; }
	virtual void getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, 
		glm::vec2& scale, float& angle) {}

	virtual void action(glm::vec2 point) {}
	virtual void select(glm::vec2 point) {}
	virtual void move(glm::vec2 point) {}
	virtual void dragOver(glm::vec2 point) {}
	virtual void drag(glm::vec2 delta, glm::vec2 point) {}

	/* GETTERS */
	IComponent* getComponent() { return &m_component; }

protected:
	glm::vec3 m_ambient = glm::vec3(1.0f);
	NS2::ColorRGBA8 m_selectedColor = NS2::ColorRGBA8(0, 255, 0, 255);
	IComponent& m_component;
	EditorGui& m_parent;

	bool drawSprite(NS2::TileSheet& sprite, const char* label = "Sprite");
	void drawShape(Shape2D& shape, const char* label = "Shape");
};

