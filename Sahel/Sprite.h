/**
* @file Light.h
* @brief Structural definition for dynamic light.
* @author Ndongmo Silatsa Fabrice
*/

#pragma once

#include "IComponent.h"
#include "ITransform.h"
#include "Shape2D.h"
#include "IDraw.h"
#include "Types.h"

#include <TileSheet.h>
#include <CoreTypes.h>
#include <glm/glm.hpp>

class ObjectLoader;
class ObjectSaver;
class SpriteEditor;

class Sprite : public IComponent
{
	friend ObjectLoader;
	friend ObjectSaver;
	friend SpriteEditor;

public:
	Sprite();

	virtual void draw(NS2::SpriteBatch& spriteBatch) const override;
	virtual void drawDebug(NS2::DebugRenderer& debugRender, const NS2::ColorRGBA8& color) const override;
	virtual const ITransform* getIBody() const override { return &m_shape; }

	/* GETTERS */
	const NS2::TileSheet& getSheet() const { return m_sheet; }
	const Shape2D& getShape() const { return m_shape; }

protected:
	virtual ITransform* getIBody() override { return &m_shape; }

	Shape2D m_shape;
	NS2::TileSheet m_sheet;
};
