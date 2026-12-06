/*!
* \file SpriteParticlePool.h
* \brief Pool of sprite particles.
* \author Ndongmo Silatsa Fabrice
* \date 27-11-2026
* \version 1.0
*/

#pragma once

#include "ParticlePool.h"
#include <ctime>
#include <random>

namespace NS2 {
	class SpriteBatch;
}

inline void updateParticle(const Emitter& e, SpriteParticle& p, float deltaTime)
{
	float timeStep = p.life / e.life;

	if (p.disapearing) {
		p.color.a = (GLubyte)(timeStep * e.endColor.a);
	}
	else {
		p.color.r = (GLubyte)e.interpolateBetweenRange((float)e.endColor.r, timeStep, (float)e.startColor.r);
		p.color.g = (GLubyte)e.interpolateBetweenRange((float)e.endColor.g, timeStep, (float)e.startColor.g);
		p.color.b = (GLubyte)e.interpolateBetweenRange((float)e.endColor.b, timeStep, (float)e.startColor.b);
		p.color.a = (GLubyte)e.interpolateBetweenRange((float)e.endColor.a, timeStep, (float)e.startColor.a);
	}

	p.shape.incrPos(p.velocity * deltaTime);
}

class EmitterParticlePool : public ParticlePool
{
public:
	~EmitterParticlePool();

	void init(int maxParticles, int maxEmitters, float decayRate,
		std::function<void(const Emitter& emitter, SpriteParticle&, float deltaTime)> updateFunc = updateParticle);

	void clear() override;
	void reset() override;
	void update(float deltaTime) override;
	void draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const override;
	void drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const override;

	void stop(int emitterIndex);
	int add(const Emitter& toAdd);
	void remove(int emitterIndex);
	void removeAll();

	Emitter* getEmitter(int index);

private:
	SpriteParticle& findNextParticle();
	unsigned int findFreeParticle();
	unsigned int findFreeEmitter();
	void swapf(float& min, float& max, float v1, float v2);
	void swapi(int& min, int& max, int v1, int v2);

	int m_lastFreeEmitter = 0;
	int m_maxEmitters = 0;
	Emitter* m_emitters = nullptr;
	SpriteParticle* m_particles = nullptr;
	static std::mt19937 m_rand;
	std::function<void(const Emitter& emitter, SpriteParticle&, float deltaTime)> m_updateFunc;
};