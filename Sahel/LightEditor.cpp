#include "LightEditor.h"
#include "EditorGui.h"
#include "PathHelper.h"
#include "ObjectManager.h"
#include "LightRenderer.h"
#include "TileRenderer.h"
#include "Level.h"

LightEditor::LightEditor(EditorGui& parent) :
	AbstractEditor(parent, m_light)
{
	m_ambient = glm::vec3(0.1f);
}

bool LightEditor::create(const std::string& path, unsigned int type)
{
	m_light.m_shape.initRotatedBox(0.0f, 0.0f, 400.0f, 400.0f, 0.0f);
	m_light.m_sheet.texture = nullptr;
	m_light.setPath(path);
	return true;
}

void LightEditor::update()
{
	glm::vec2 size = m_parent.getScreenSize();
	m_tile.setPosX(0);
	m_tile.setPosY(0);
	m_tile.setTexWidth(static_cast<int>(size.x));
	m_tile.setTexHeight(static_cast<int>(size.y));
	m_tile.setTexture(m_parent.getResourceManager().getTexture(TILE_ASSET));

	m_light.m_shape.setCenter(m_parent.getScreenCenter());
}

void LightEditor::onDraw()
{
	ImGui::ColorEdit3("Ambient", &m_ambient.x);

	/* Creation Sprite Group */
	if (drawSprite(m_light.m_sheet) && m_light.m_sheet.texture != nullptr) {
		m_light.m_shape.setWidth((float)m_light.m_sheet.texture->width);
		m_light.m_shape.setHeight((float)m_light.m_sheet.texture->height);
	}
	/* Creation Shape Group */
	drawShape(m_light.m_shape);
}

std::string LightEditor::getName() const
{
	return "Light Editor";
}

bool LightEditor::load(const std::string& path)
{
	return m_parent.getObjectManager().loadUnique(path, m_light);
}

bool LightEditor::save()
{
	return m_parent.getObjectManager().save(m_light.getPath(), m_light);
}

void LightEditor::draw(LightRenderer& lightRenderer, const glm::vec4& box)
{
	lightRenderer.draw(m_light);
}

void LightEditor::draw(TileRenderer& tileRenderer, const glm::vec4& box)
{
	tileRenderer.draw(m_tile);
}

void LightEditor::drawDebug(LightRenderer& lightRenderer, const glm::vec4& box)
{
	lightRenderer.drawDebug(m_light);
}

void LightEditor::getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle)
{
	name = "LIGHT";
	pos = m_light.m_shape.getPos();
	size = m_light.m_shape.getDims();
	scale = m_light.m_shape.getScale();
	angle = m_light.m_shape.getAngle();
}
