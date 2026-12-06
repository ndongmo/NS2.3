#include "EmitterParticlePool.h"
#include "MathUtils.h"
#include <SpriteBatch.h>
#include <DebugRenderer.h>
#include <glm\gtx\rotate_vector.hpp>

std::mt19937 EmitterParticlePool::m_rand((unsigned int)time(nullptr));

EmitterParticlePool::~EmitterParticlePool()
{
	clear();
}

void EmitterParticlePool::init(int maxParticles, int maxEmitters, float decayRate,
	std::function<void(const Emitter & emitter, SpriteParticle&, float deltaTime)> updateFunc)
{
	m_maxParticles = maxParticles;
	m_maxEmitters = maxEmitters;
	m_decayRate = decayRate;
	m_updateFunc = updateFunc;
	m_emitters = new Emitter[m_maxEmitters];
	m_particles = new SpriteParticle[m_maxParticles];
}

void EmitterParticlePool::clear()
{
	if (m_particles != nullptr) {
		delete[] m_particles;
		m_particles = nullptr;
	}
	if (m_emitters != nullptr) {
		delete[] m_emitters;
		m_emitters = nullptr;
	}
}

void EmitterParticlePool::reset()
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		m_particles[i].life = 0.0f;
	}
	for (int i = 0; i < m_maxEmitters; i++) {
		m_emitters[i].emitLife = 0.0f;
		m_emitters[i].elapsedTime = 0.0f;
	}
}

void EmitterParticlePool::update(float deltaTime)
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		if (m_particles[i].life > 0.0f) {
			SpriteParticle& p = m_particles[i];
			Emitter& e = m_emitters[p.parent];
			m_updateFunc(e, p, deltaTime);
			p.life -= m_decayRate * deltaTime;

			if (p.life <= 0.0f && !p.disapearing) {
				p.life = e.life;
				p.disapearing = true;
			}
		}
	}

	for (int i = 0; i < m_maxEmitters; i++) {
		if (m_emitters[i].emitLife == 0.0f) return; //-1 for infinite emitters

		Emitter& e = m_emitters[i];
		float min, max;
		int imin, imax;

		if (e.elapsedTime <= 0) {
			std::uniform_int_distribution<int> randNb(e.emitRange.x, e.emitRange.y);
			int emissionRate = randNb(m_rand);
			if (e.source != nullptr) {
				e.source->setPosition(e.pos);
			}
			swapf(min, max, 0.0f, e.angle);
			std::uniform_real_distribution<float> randAngle(min, max);
			swapf(min, max, e.velXRange.x, e.velXRange.y);
			std::uniform_real_distribution<float> randVelocityX(min, max);
			swapf(min, max, e.velYRange.x, e.velYRange.y);
			std::uniform_real_distribution<float> randVelocityY(min, max);
			swapf(min, max, e.sizeRange.x, e.sizeRange.y);
			std::uniform_real_distribution<float> randSize(min, max);
			std::uniform_real_distribution<float> randAngleFlow(0.0f, e.angleFlow);
			std::uniform_int_distribution<int> randDim(1, e.texDims.x * e.texDims.y);
			swapi(imin, imax, e.depthRange.x, e.depthRange.y);
			std::uniform_int_distribution<int> randDepth(imin, imax);

			for (int j = 0; j < emissionRate; j++) {
				SpriteParticle& p = findNextParticle();
				float width = randSize(m_rand);
				float height = width;
				if (e.texture != nullptr) {
					height = e.getHeight(width);
				}
				p.parent = i;
				p.disapearing = false;
				p.life = e.life;
				p.color = e.startColor;
				p.depth = randDepth(m_rand);
				p.uvRect = e.getUVRect(randDim(m_rand));
				p.velocity.x = randVelocityX(m_rand);
				p.velocity.y = randVelocityY(m_rand);
				p.velocity = glm::rotate(p.velocity, randAngleFlow(m_rand));
				p.shape.setWidth(width);
				p.shape.setHeight(height);
				p.shape.setAngle(DegToRad(randAngle(m_rand)));
				p.shape.setCenter(e.pos);
			}
			e.elapsedTime = e.emitStep;
		}
		else {
			e.elapsedTime -= deltaTime;
		}

		if (e.emitLife > 0.0f) {
			e.emitLife -= deltaTime;
			if (e.emitLife < 0.0f) {
				e.emitLife = 0.0f; // always keep 0.0f for finished emitters
			}
		}
	}
}

void EmitterParticlePool::draw(NS2::SpriteBatch & spriteBatch, const glm::vec4 & cameraBox) const
{
	for (unsigned int i = 0; i < m_maxParticles; i++) {
		SpriteParticle& p = m_particles[i];
		Emitter& e = m_emitters[p.parent];
		if (p.life > 0.0f && MathUtils::isBoxInView(p.shape, cameraBox) && e.texture != nullptr) {
			spriteBatch.draw(p.shape.getPoints(), p.uvRect, p.depth, e.texture->id, p.color);
		}
	}
}

void EmitterParticlePool::drawDebug(NS2::DebugRenderer & debugRenderer, const glm::vec4 & cameraBox) const
{
	for (int i = 0; i < m_maxEmitters; i++) {
		const Emitter& e = m_emitters[i];
		if (MathUtils::isBoxCollide(e.pos, e.sizeRange.y, e.sizeRange.y, cameraBox) && e.emitLife != 0.0f) {
			e.drawDebug(debugRenderer, m_debugColor);
		}
	}
}

void EmitterParticlePool::stop(int emitterIndex)
{
	if (emitterIndex >= 0 && emitterIndex < m_maxEmitters) {
		m_emitters[emitterIndex].setIndex(-1);
		m_emitters[emitterIndex].emitLife = 0.0f;

		for (unsigned int i = 0; i < m_maxParticles; i++) {
			if (m_particles[i].parent == emitterIndex) {
				m_particles[i].life = 0.0f;
			}
		}
	}
}

int EmitterParticlePool::add(const Emitter & toAdd)
{
	int emitterIndex = findFreeEmitter();
	m_emitters[emitterIndex] = toAdd;
	m_emitters[emitterIndex].elapsedTime = 0.0f;
	return emitterIndex;
}

void EmitterParticlePool::remove(int emitterIndex)
{
	for (int i = 0; i < m_maxEmitters; i++) {
		if (m_emitters[i].getIndex() == emitterIndex) {
			m_emitters[i].setIndex(-1);
			m_emitters[i].emitLife = 0.0f;
		}
	}
}

void EmitterParticlePool::removeAll()
{
	for (int i = 0; i < m_maxEmitters; i++) {
		m_emitters[i].setIndex(-1);
		m_emitters[i].emitLife = 0.0f;
	}
	for (unsigned int j = 0; j < m_maxParticles; j++) {
		m_particles[j].life = 0.0f;
	}
}

Emitter* EmitterParticlePool::getEmitter(int index)
{
	if (index >= 0 && index < m_maxEmitters) {
		return &m_emitters[index];
	}
	return nullptr;
}

SpriteParticle& EmitterParticlePool::findNextParticle()
{
	return m_particles[findFreeParticle()];
}

unsigned int EmitterParticlePool::findFreeParticle()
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

unsigned int EmitterParticlePool::findFreeEmitter()
{
	for (int i = m_lastFreeEmitter; i < m_maxEmitters; i++) {
		if (m_emitters[i].emitLife == 0.0f) {
			m_lastFreeEmitter = i;
			return i;
		}
	}
	for (int i = 0; i < m_lastFreeEmitter; i++) {
		if (m_emitters[i].emitLife == 0.0f) {
			m_lastFreeEmitter = i;
			return i;
		}
	}

	// No emitters are free, so override first emitter
	return 0;
}

void EmitterParticlePool::swapf(float& min, float& max, float v1, float v2)
{
	min = v1;
	max = v2;
	if (v1 > v2) {
		min = v2;
		max = v1;
	}
}

void EmitterParticlePool::swapi(int& min, int& max, int v1, int v2)
{
	min = v1;
	max = v2;
	if (v1 > v2) {
		min = v2;
		max = v1;
	}
}
