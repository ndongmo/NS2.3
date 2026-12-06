/*!
* \file FontParticlePool.h
* \brief Pool of font particles.
* \author Ndongmo Silatsa Fabrice
* \date 27-11-2026
* \version 1.0
*/

#pragma once

#include "ParticlePool.h"

namespace NS2 {
	class SpriteBatch;
	class SpriteFont;
	class DebugRenderer;
}

class FontParticlePool : public ParticlePool
{
public:
	~FontParticlePool();

	void init(int maxParticles, float decayRate, NS2::SpriteFont* font,
		std::function<void(FontParticle&, float deltaTime)> updateFunc);

	void clear() override;
	void reset() override;
	void update(float deltaTime) override;
	void draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const override;
	void drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const override;

	void add(const FontParticle& toAdd);
	FontParticle& findNextParticle();
private:
	unsigned int findFreeParticle();

	NS2::SpriteFont* m_font;
	FontParticle* m_particles = nullptr;		
	std::function<void(FontParticle&, float deltaTime)> m_updateFunc;
};