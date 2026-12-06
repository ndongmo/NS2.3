#include "Level.h"
#include "Entity.h"
#include "Light.h"
#include "PathHelper.h"
#include <Logger.h>
#include <ResourceManager.h>
#include <algorithm>
#include <iostream>

inline constexpr int MAX_BULLETS = 20;
inline constexpr int MAX_EMITTERS = 5;
inline constexpr int MAX_ENTITY_PARTICLES = 50;
inline constexpr int MAX_FONT_PARTICLES = 10;
inline constexpr int MAX_EMITTER_PARTICLES = 10;
inline constexpr int NB_PARTICLES = 10;

inline void updateSpriteParticle(SpriteParticle& p, float deltaTime)
{
	p.shape.incrPos(p.velocity * deltaTime);
	p.velocity *= (1.0f / 1.2f);
	p.color.a = static_cast<GLubyte>(p.life * 255.0f);
}
inline void updateFontParticle(FontParticle& particle, float deltaTime)
{
	particle.destRect.x += particle.velocity.x * deltaTime;
	particle.destRect.y += particle.velocity.y * deltaTime;
	particle.color.a = (GLbyte)(particle.life * 255.0f);
}
inline void updateEmitterParticle(const Emitter& e, SpriteParticle& p, float deltaTime)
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

Level::Level() = default;

Level::~Level()
{
    clear();
}

void Level::init(int width, int height, NS2::ResourceManager& rsceMan)
{
    m_weather.init(*this);
    m_tileGrid.init(width, height);

	m_spriteParticle.init(MAX_ENTITY_PARTICLES, 2.0f, updateSpriteParticle);
	m_spriteParticleLight.init(MAX_ENTITY_PARTICLES, 2.0f, updateSpriteParticle);
	m_emitterParticle.init(MAX_EMITTERS, MAX_EMITTER_PARTICLES, 2.0f, updateEmitterParticle);
	m_emitterParticleLight.init(MAX_EMITTERS, MAX_EMITTER_PARTICLES, 2.0f, updateEmitterParticle);
	m_fontParticle.init(MAX_FONT_PARTICLES, 0.5f, rsceMan.getFont(PathHelper::getFontPath("chintzy"), 14.0f), updateFontParticle);

	m_particleEng.clear();
	m_particleEng.add(&m_spriteParticle);
	m_particleEng.add(&m_emitterParticle);
	m_particleEng.add(&m_fontParticle);

	m_particleEngLight.clear();
	m_particleEngLight.add(&m_spriteParticleLight);
	m_particleEngLight.add(&m_emitterParticleLight);
}

void Level::clear()
{
    m_entities.clear();
    m_lights.clear();
    m_sprites.clear();
	m_emitters.clear();
}

void Level::update(float deltaTime)
{
	m_particleEng.update(deltaTime);
	m_particleEngLight.update(deltaTime);
}
