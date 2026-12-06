/*!
* \file ParticlePool.h
* \brief Particle Pool interface.
* \author Ndongmo Silatsa Fabrice
* \date 24-11-2026
* \version 2.0
*/

#pragma once

#include "Particle.h"

#include <string>
#include <functional>
#include <glm\glm.hpp>


namespace NS2 {
	class SpriteBatch;
	class DebugRenderer;
}

class ParticlePool
{
public:
	virtual void clear() = 0;
	virtual void reset() = 0;
	virtual void update(float deltaTime) = 0;
	virtual void draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const = 0;
	virtual void drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const = 0;

protected:
	float m_decayRate = 0.0f;										/* life reduction rate after */
	unsigned int m_lastFreeParticle = 0;							/* Index of last free particle */
	unsigned int m_maxParticles = 0;								/* Maximum number of particle */
	NS2::ColorRGBA8 m_debugColor = NS2::ColorRGBA8(0, 255, 0, 255);
};