/*!
* \file ParticleEngine.h
* \brief Simple particle 2D engine.
* \author Ndongmo Silatsa Fabrice
* \date 27-11-2026
* \version 2.0
*/

#pragma once

#include <vector>
#include <glm\glm.hpp>

class ParticlePool;
namespace NS2 {
	class SpriteBatch;
	class DebugRenderer;
}


class ParticleEngine
{
public:
	~ParticleEngine();

	/*!
	* \brief Add a particle pool to the particle engine.
	*/
	void add(ParticlePool* pool);
	/*!
	* \brief Clear particle pool.
	*/
	void clear();
	/*!
	* \brief Update all particles.
	*/
	void update(float deltaTime);
	/*!
	* \brief Draw all particles.
	*/
	void draw(NS2::SpriteBatch& spriteBatch, const glm::vec4& cameraBox) const;
	/*!
	* \brief Draw all particles in debug mode.
	*/
	void drawDebug(NS2::DebugRenderer& debugRenderer, const glm::vec4& cameraBox) const;

private:
	std::vector<ParticlePool*> m_pools; /* Array of particle pools */
};