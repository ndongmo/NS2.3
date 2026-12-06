#include "SpriteParticlePool.h"
#include "MathUtils.h"
#include <SpriteBatch.h>
#include <DebugRenderer.h>

SpriteParticlePool::~SpriteParticlePool()
{
	clear();
}

void SpriteParticlePool::init(int maxParticles, float decayRate,
	std::function<void(SpriteParticle&, float deltaTime)> updateFunc)
{
	m_maxParticles = maxParticles;
	m_decayRate = decayRate;
	m_updateFunc = updateFunc;
	m_particles = new SpriteParticle[m_maxParticles];
}

void SpriteParticlePool::clear()
{
	if (m_particles != nullptr) {
		delete[] m_particles;
		m_particles = nullptr;
	}
}

void SpriteParticlePool::reset()
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		m_particles[i].life = 0.0f;
	}
}

void SpriteParticlePool::update(float deltaTime)
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		if (m_particles[i].life > 0.0f) {
			m_updateFunc(m_particles[i], deltaTime);
			m_particles[i].life -= m_decayRate * deltaTime;
		}
	}
}

void SpriteParticlePool::draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		SpriteParticle& p = static_cast<SpriteParticle&>(m_particles[i]);
		if (p.life > 0.0f && MathUtils::isBoxInView(p.shape, cameraBox) && p.texttureID >= 0) {
			spriteBatch.draw(p.shape.getPoints(), p.uvRect, p.depth, p.texttureID, p.color);
		}
	}
}

void SpriteParticlePool::drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		SpriteParticle& p = static_cast<SpriteParticle&>(m_particles[i]);
		if (p.life > 0.0f && MathUtils::isBoxInView(p.shape, cameraBox)) {
			debugRenderer.drawPolygon(p.shape.getPoints(), m_debugColor);
		}
	}
}

void SpriteParticlePool::add(const SpriteParticle& toAdd)
{
	m_particles[findFreeParticle()] = toAdd;
}

SpriteParticle& SpriteParticlePool::findNextParticle()
{
	return m_particles[findFreeParticle()];
}

unsigned int SpriteParticlePool::findFreeParticle()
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
