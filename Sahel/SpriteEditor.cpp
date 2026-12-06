#include "SpriteEditor.h"
#include "EditorGui.h"
#include "ObjectManager.h"
#include "EntityRenderer.h"

SpriteEditor::SpriteEditor(EditorGui& parent) :
	AbstractEditor(parent, m_sprite)
{}

bool SpriteEditor::create(const std::string& path, unsigned int type)
{
	m_sprite.m_shape.initRotatedBox(0.0f, 0.0f, 400.0f, 400.0f, 0.0f);
	m_sprite.m_sheet.texture = nullptr;
	m_sprite.setPath(path);
	return true;
}

void SpriteEditor::update()
{
	m_sprite.m_shape.setCenter(m_parent.getScreenCenter());
}

void SpriteEditor::onDraw()
{
	/* Creation Sprite Group */
	if (drawSprite(m_sprite.m_sheet) && m_sprite.m_sheet.texture != nullptr) {
		m_sprite.m_shape.setWidth((float)m_sprite.m_sheet.texture->width);
		m_sprite.m_shape.setHeight((float)m_sprite.m_sheet.texture->height);
	}
	/* Creation Shape Group */
	drawShape(m_sprite.m_shape);
}

std::string SpriteEditor::getName() const
{
	return "Sprite Editor";
}

bool SpriteEditor::load(const std::string& path)
{
	return m_parent.getObjectManager().loadUnique(path, m_sprite);
}

bool SpriteEditor::save()
{
	return m_parent.getObjectManager().save(m_sprite.getPath(), m_sprite);
}

void SpriteEditor::draw(EntityRenderer& renderer, const glm::vec4& box)
{
	renderer.draw(m_sprite);
}

void SpriteEditor::drawDebug(EntityRenderer& renderer, const glm::vec4& box)
{
	renderer.drawDebug(m_sprite);
}

void SpriteEditor::getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle)
{
	name = "SPRITE";
	pos = m_sprite.m_shape.getPos();
	size = m_sprite.m_shape.getDims();
	scale = m_sprite.m_shape.getScale();
	angle = m_sprite.m_shape.getAngle();
}
