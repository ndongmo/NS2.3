#include "Renderer.h"
#include "IDraw.h"
#include <SpriteBatch.h>
#include <DebugRenderer.h>

Renderer::Renderer(NS2::SpriteBatch& spriteBatch, NS2::DebugRenderer& debugRenderer)
	: m_spriteBatch(spriteBatch), m_debugRenderer(debugRenderer)
{
	m_debugColor = NS2::ColorRGBA8(255, 255, 255, 255);
}

void Renderer::draw(const IDraw& drawable)
{
	drawable.draw(m_spriteBatch);
}

void Renderer::drawDebug(const IDraw& drawable)
{
	drawable.drawDebug(m_debugRenderer, m_debugColor);
}

