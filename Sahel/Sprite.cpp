#include "Sprite.h"
#include "ObjectManager.h"

Sprite::Sprite() = default;

void Sprite::draw(NS2::SpriteBatch& spriteBatch) const
{
	if (m_sheet.texture != nullptr) {
		spriteBatch.draw(m_shape.getPoints(), m_sheet);
	}
}

void Sprite::drawDebug(NS2::DebugRenderer& debugRender, const NS2::ColorRGBA8& color) const
{
	debugRender.drawPolygon(m_shape.getPoints(), color);
}