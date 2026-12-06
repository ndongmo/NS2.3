/*!
* \file SpriteParticlePool.h
* \brief Pool of sprite particles.
* \author Ndongmo Silatsa Fabrice
* \date 27-11-2026
* \version 1.0
*/

#pragma once

#include "ParticlePool.h"

namespace NS2 {
	class SpriteBatch;
	class DebugRenderer;
}

class SpriteParticlePool : public ParticlePool
{
public:
	~SpriteParticlePool();

	void init(int maxParticles, float decayRate,
		std::function<void(SpriteParticle&, float deltaTime)> updateFunc);

	void clear() override;
	void reset() override;
	void update(float deltaTime) override;
	void draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const override;
	void drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const override;

	void add(const SpriteParticle& toAdd);
	SpriteParticle& findNextParticle();
private:
	unsigned int findFreeParticle();

	SpriteParticle* m_particles = nullptr;
	std::function<void(SpriteParticle&, float deltaTime)> m_updateFunc;
};