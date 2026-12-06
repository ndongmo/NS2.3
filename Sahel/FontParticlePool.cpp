#include "FontParticlePool.h"
#include "MathUtils.h"
#include <SpriteBatch.h>
#include <SpriteFont.h>
#include <DebugRenderer.h>

FontParticlePool::~FontParticlePool()
{
	clear();
}

void FontParticlePool::init(int maxParticles, float decayRate, NS2::SpriteFont* font,
	std::function<void(FontParticle&, float deltaTime)> updateFunc)
{
	m_font = font;
	m_maxParticles = maxParticles;
	m_decayRate = decayRate;
	m_updateFunc = updateFunc;
	m_particles = new FontParticle[m_maxParticles];
}

void FontParticlePool::clear()
{
	if (m_particles != nullptr) {
		delete[] m_particles;
		m_particles = nullptr;
	}
}

void FontParticlePool::reset()
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		m_particles[i].life = 0.0f;
	}
}

void FontParticlePool::update(float deltaTime)
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		if (m_particles[i].life > 0.0f) {
			m_updateFunc(m_particles[i], deltaTime);
			m_particles[i].life -= m_decayRate * deltaTime;
		}
	}
}

void FontParticlePool::draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		FontParticle& p = m_particles[i];
		if (p.life > 0.0f && MathUtils::isBoxInView(p.destRect, cameraBox) && !p.text.empty()) {
			m_font->draw(spriteBatch, p.text.c_str(), p.destRect, p.depth, p.color);
		}
	}
}

void FontParticlePool::drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		FontParticle& p = m_particles[i];
		if (p.life > 0.0f && MathUtils::isBoxInView(p.destRect, cameraBox)) {
			debugRenderer.drawBox(p.destRect, m_debugColor);
		}
	}
}

void FontParticlePool::add(const FontParticle& toAdd)
{
	m_particles[findFreeParticle()] = toAdd;
}

FontParticle& FontParticlePool::findNextParticle()
{
	return m_particles[findFreeParticle()];
}

unsigned int FontParticlePool::findFreeParticle()
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		unsigned int j = (i + m_lastFreeParticle) % m_maxParticles;
		if (m_particles[j].life <= 0.0f) {
			m_lastFreeParticle = j;
			return j;
		}
	}

	// No particles are free, so override first particle
	return 0;
}
