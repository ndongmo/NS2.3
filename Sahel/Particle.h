/*!
* \file Particle.h
* \brief Particle structures.
* \author Ndongmo Silatsa Fabrice
* \date 24-11-2026
* \version 2.0
*/

#pragma once

#include "Shape2D.h"
#include "IComponent.h"

#include <string>
#include <glm\glm.hpp>
#include <CoreTypes.h>
#include <DebugRenderer.h>

constexpr float EMITTER_RADIUS = 50.0f;

/*!
* \brief Sprite Paticle structure.
*/
struct SpriteParticle
{
	SpriteParticle() 
	{
		shape.initRotatedBox(0.0f, 0.0f, 10.0f, 10.0f, 0.0f);
	}

	float life = 0.0f;
	float angle = 0.0f;
	int parent = -1;
	bool disapearing = false;
	GLubyte depth = 0;
	glm::vec2 velocity = glm::vec2(0.0f);
	NS2::ColorRGBA8 color;

	glm::vec4 uvRect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
	GLuint texttureID = -1;
	Shape2D shape;
};

/*!
* \brief Font Paticle structure.
*/
struct FontParticle
{
	float life = 0.0f;
	float angle = 0.0f;
	int parent = -1;
	bool disapearing = false;
	GLubyte depth = 0;
	glm::vec2 velocity = glm::vec2(0.0f);
	NS2::ColorRGBA8 color;

	std::string text;
	glm::vec4 destRect = glm::vec4(0.0f);
};

/*!
* \brief Interface for emitter source.
*/
class IEmitter
{
public:
	virtual void setPosition(glm::vec2& pos) = 0;
};
class Emitter : public IComponent
{
public:
	virtual void drawDebug(NS2::DebugRenderer& debugRender, const NS2::ColorRGBA8& color) const override {
		debugRender.drawCircle(pos, color, EMITTER_RADIUS);
		debugRender.drawCircle(pos, color, sizeRange.y);
	}
	const glm::vec4& getUVRect(int index)
	{
		if (texDims.x * texDims.y > 1) {
			int xTile = index % texDims.x;
			int yTile = index / texDims.x;
			uvRect.x = xTile / static_cast<float>(texDims.x);
			uvRect.y = yTile / static_cast<float>(texDims.y);
			uvRect.z = 1.0f / static_cast<float>(texDims.x);
			uvRect.w = 1.0f / static_cast<float>(texDims.y);
		}
		else {
			uvRect.x = uvRect.y = 0.0f;
			uvRect.z = uvRect.w = 1.0f;
		}
		return uvRect;
	}
	float getHeight(float width) {
		return 
			(width * (static_cast<float>(texture->height) / texDims.y)) / 
			(static_cast<float>(texture->width) / texDims.x);
	}
	float interpolateBetweenRange(float min, float timeStep, float max) const
	{
		return min + (max - min) * timeStep;
	}

	bool light = false;					/* Light style emitter */
	float life = 1.0f;					/* particles' life */
	float angleFlow = 360.0f;			// Min angle range of particles' flow
	float angle = 360.0f;				// Min angle range for particle rotation
	float emitLife = 1.0f;				// emitter life
	float emitStep = 1.0f;				// emission interval time
	float elapsedTime = 0.0f;			// elapsed time since the last step

	glm::ivec2 texDims = glm::ivec2(1, 1);		// particles texture dimension width, height
	glm::ivec2 emitRange = glm::ivec2(1, 5);	// particles emission range per frame
	glm::ivec2 depthRange = glm::ivec2(0);		// particles depth range
	glm::vec2 sizeRange = glm::vec2(1.0f);		// particles' size range
	glm::vec2 velXRange = glm::vec2(0.0f);		// particles' velocity x range
	glm::vec2 velYRange = glm::vec2(0.0f);		// particles' velocity y range

	glm::vec2 pos = glm::vec2(0.0f);
	glm::vec4 uvRect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);

	NS2::GLTexture* texture = nullptr;	// particles' texture
	NS2::ColorRGBA8 startColor;			// particles' color
	NS2::ColorRGBA8 endColor;			// particles' color
	IEmitter* source = nullptr;
};