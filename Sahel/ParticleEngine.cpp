#include "ParticleEngine.h"
#include "ParticlePool.h"
#include <SpriteBatch.h>
#include <DebugRenderer.h>

ParticleEngine::~ParticleEngine(void)
{
	m_pools.clear();
}

void ParticleEngine::add(ParticlePool* pool)
{
	m_pools.push_back(pool);
}

void ParticleEngine::clear()
{
	m_pools.clear();
}

void ParticleEngine::update(float deltaTime)
{
	for (auto& pb : m_pools) {
		pb->update(deltaTime);
	}
}

void ParticleEngine::draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const
{
	for (auto& pb : m_pools) {
		pb->draw(spriteBatch, cameraBox);
	}
}

void ParticleEngine::drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const
{
	for (auto& pb : m_pools) {
		pb->drawDebug(debugRenderer, cameraBox);
	}
}