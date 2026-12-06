/*!
* \file BodyPart.h
* \brief Part of a physical body.
* \author Ndongmo Silatsa Fabrice
* \date 05-04-2017
* \version 2.0
*/

#pragma once

#include "Shape2D.h"
#include "Joint2D.h"
#include "ILinkedBody.h"
#include "IComponent.h"

#include <TileSheet.h>

class Body;
class PartEditor;
class BodyEditor;
class ObjectLoader;
class ObjectSaver;

/*!
* \brief BodyPart class.
*/
class Part : public ILinkedBody, public ITransform, public IComponent
{
	friend Body;
	friend PartEditor;
	friend BodyEditor;
	friend ObjectLoader;
	friend ObjectSaver;

public:
	friend std::ostream& operator<<(std::ostream& os, const Part& p);
	virtual void draw(NS2::SpriteBatch& spriteBatch) const override;
	virtual void drawDebug(NS2::DebugRenderer& debugRender, const NS2::ColorRGBA8& color) const override;
	virtual const ITransform* getIBody() const override { return this; }

	void init(PartType type, int index, int oppositePart, NS2::GLTexture* texture);
	void incrColor(int16_t r, int16_t g, int16_t b, int16_t a);

	/* SETTERS */
	void setParentJoint(unsigned int jointIndex) { m_parentJoint = jointIndex; }
	void setTexture(NS2::GLTexture* text) { m_sprite.texture = text; }
	void setHidden(bool hidden) { m_hidden = hidden; }

	/* GETTERS */
	bool canCollide() const { return m_collide; }
	bool isScalable() const { return m_scalable; }
	bool isHidden() const { return m_hidden; }
	PartType getType() const { return m_type; }
	MaterialType getMaterial() const { return m_material; }
	int getParentJoint() const { return m_parentJoint; }
	int getOppositePart() const { return m_oppositePart; }
	const NS2::TileSheet& getSprite() const { return m_sprite; }
	const Shape2D& getShape()const { return m_shape; }
	const Shape2D& getDrawShape()const { return m_drawShape; }
	const std::vector<unsigned int>& getJoints(){ return m_joints; }

private:
	void addJoint(unsigned int jointIndex);
	virtual ITransform* getIBody() override { return this; }
	virtual glm::vec2 getPos() const override;
	virtual glm::vec2 getDims() const override;
	virtual glm::vec2 getScale() const override;
	virtual glm::vec2 getCenter() const override;
	virtual float getAngle() const override;
	virtual void rotate(float angle) override;
	virtual void scale(glm::vec2 scale) override;
	virtual void incrPos(glm::vec2 pos) override;
	virtual void rotate(float angle, glm::vec2 pos) override;
	virtual void scale(glm::vec2 scale, glm::vec2 pos) override;
	virtual void move(const Move2D& m, glm::vec2 pos) override;

	bool m_hidden = false;					/* Informs if the part should be hidden */
	bool m_collide = true;					/* Informs if the part can collide */
	bool m_scalable = false;				/* Informs if the tile sheet can be scaled */
	int m_parentJoint = -1;					/* Index of the parent joint */
	int m_oppositePart = -1;				/* Index of the opposite part */
	PartType m_type = PartType::PART_HEAD;	/* Type of the part */
	MaterialType m_material = MaterialType::ORGANIC;		/* Part material type */
	Shape2D m_shape;						/* Collision shape */
	Shape2D m_drawShape;					/* Draw Shape of the body part */
	NS2::TileSheet m_sprite;				/* Part sprite */
	std::vector<unsigned int> m_joints;		/* All related parts */
};