/*!
* \file SpriteEditor.h
* \brief Sprite editor.
* \author Ndongmo Silatsa Fabrice
* \date 16-04-2020
* \version 2.0
*/

#pragma once

#include "AbstractEditor.h"
#include "Sprite.h"

#include <glm/glm.hpp>

class EditorGui;
class EntityRenderer;

class SpriteEditor : public AbstractEditor
{
public:
	SpriteEditor(EditorGui& parent);

	virtual bool create(const std::string& path, unsigned int type) override;
	virtual void update() override;
	virtual void onDraw() override;
	virtual std::string getName() const override;
	virtual bool load(const std::string& path) override;
	virtual bool save() override;
	virtual void draw(EntityRenderer& renderer, const glm::vec4& box) override;
	virtual void drawDebug(EntityRenderer& renderer, const glm::vec4& box) override;
	virtual void getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle) override;

private:
	Sprite m_sprite;
};