#include "LightRenderer.h"
#include "Level.h"
#include "Light.h"
#include <MathUtils.h>
#include <SpriteBatch.h>
#include <DebugRenderer.h>
#include <GLSLProgram.h>

constexpr int MAX_LIGHTS = 32;

LightRenderer::LightRenderer(NS2::SpriteBatch& spriteBatch, NS2::DebugRenderer& debugRenderer)
	: Renderer(spriteBatch, debugRenderer)
{
	m_debugColor.setColor(0, 255, 128, 255);
}

void LightRenderer::render(Level& level, const glm::vec4& box)
{
	for (auto& light : level.getLights()) {
		if (MathUtils::isBoxInView(light->getShape(), box)) {
			light->draw(m_spriteBatch);
		}
	}

	level.getParticleEngLight().draw(m_spriteBatch, box);
}

void LightRenderer::renderDebug(Level& level, const glm::vec4& box)
{
	for (auto& light : level.getLights()) {
		if (MathUtils::isBoxInView(light->getShape(), box)) {
			m_debugRenderer.drawPolygon(light->getShape().getPoints(), m_debugColor);
		}
	}
	for (auto& emitter : level.getEmitters()) {
		if (emitter->light && MathUtils::isCircleInView(emitter->pos, EMITTER_RADIUS, box)) {
			emitter->drawDebug(m_debugRenderer, m_debugColor);
		}
	}
}
