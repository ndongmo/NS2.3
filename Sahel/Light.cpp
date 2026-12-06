#include "Light.h"
#include "ObjectManager.h"
#include "MathUtils.h"

std::mt19937 Light::m_rand((unsigned int)time(nullptr));
std::uniform_int_distribution<int> Light::m_randPercent(0, 100);

Light::Light() = default;

void Light::draw(NS2::SpriteBatch& spriteBatch) const
{
	if (m_sheet.texture != nullptr && m_active && 
		(m_brokenPercent == 0 || (m_brokenPercent < m_randPercent(m_rand)))) {
		spriteBatch.draw(m_shape.getPoints(), m_sheet);
	}
}