#include "Body.h"
#include "MathUtils.h"

#pragma region PUBLIC CLASS METHODS ---------------------------------------------------------------------------------

void Body::init(float posX, float posY, float scaleX, float scaleY, float angle)
{
	m_initAngle = angle;
	m_initPos.x = posX;
	m_initPos.y = posY;
	m_initScale.x = scaleX;
	m_initScale.y = scaleY;

	rotate(m_initAngle);
	scale(m_initScale);
	setPos(m_initPos);
}

void Body::reinit()
{
	m_needUpdate = true;

	// order is important!
	setAngle(m_initAngle);
	setScale(m_initScale);
	setPos(m_initPos);
}

std::ostream& operator<<(std::ostream& os, const Body& b)
{
	os << "Body[mass(" << b.m_mass << "),";
	for (uint16_t i = 0; i < b.m_parts.size(); i++)
		os << "part" << i << ": [" << b.m_parts[i] << "];";
	os << "]";
	return os;
}

void Body::attach(ITransform* body, unsigned int partIndex)
{
	if (body != nullptr && partIndex < m_parts.size()) {
		m_parts[partIndex].lattach(body);
	}
}
void Body::detach(ITransform* body, unsigned int partIndex)
{
	if (body != nullptr && partIndex < m_parts.size()) {
		m_parts[partIndex].ldetach(body);
	}
}
void Body::detachAll()
{
	for (auto& part : m_parts)
		part.ldetachAll();
}
void Body::setPart(unsigned int index, Part& part)
{
	part.m_index = index;
	m_parts[index] = part;
}

void Body::addAngularImpulse(float angle)
{
	m_angularVelocity += angle;
}
void Body::addImpulse(glm::vec2 impulse)
{
	m_forces += impulse;
}
void Body::applyImpulse(float friction, float deltaTime)
{
	m_forces *= friction;

	incrPos(m_forces);
	m_forces = glm::vec2(0.0f);
}

void Body::updateAABB(AABB& aabb, EntityState state)
{
	if (state == EntityState::DYNAMIC) {
		m_shape.computeDynamicAABB(aabb);
	}
	else if (state == EntityState::KINEMATIC) {
		m_shape.computeStaticAABB(aabb);
	}
	else {
		if (m_parts.size() == 1) {
			m_parts[0].getShape().computeStaticAABB(aabb);
		}
		else {
			m_shape.computeStaticAABB(aabb);
		}
	}
	m_needUpdate = false;
}

bool Body::needToUpdate(AABB& aabb) const
{
	return m_needUpdate && MathUtils::isBoxOutView(m_shape, aabb);
}

void Body::applyForces(float deltaTime)
{
	if (m_angularVelocity != 0.0f || m_forces.x != 0.0f || m_forces.y != 0.0f) {
		rotate(m_angularVelocity * deltaTime * m_angularSpeed);
		incrPos(m_forces);

		m_forces = glm::vec2(0.0f);
		m_angularVelocity = 0.0f;
		m_needUpdate = true;
	}
}
float Body::getDepth() const
{
	float depth = DepthType::DEPTH_GROUND;

	for (auto& p : m_parts) {
		if (p.getSprite().depth > depth)
			depth = p.getSprite().depth;
	}
	return depth;
}
glm::vec2 Body::getCenter() const
{
	if (m_parts.empty())
		return m_shape.getCenter();
	else if (m_parts[0].m_parentJoint >= 0) 
		return  m_joints[m_parts[0].m_parentJoint].point;
	else 
		return m_parts[0].getShape().getCenter();
}
glm::vec2 Body::getPos() const
{
	return getShape().getPos();
}
glm::vec2 Body::getMidleFacePoint() const
{
	return (getRealShape().getPos(NS2::BR) + getRealShape().getPos(NS2::TR)) / 2.0f;
}
int Body::getOppositeJoint(int jointIndex) const
{
	int opposite = m_parts[m_joints[jointIndex].child].getOppositePart();
	if (opposite >= 0) {
		opposite = m_parts[opposite].m_parentJoint;
	}
	return opposite;
}
#pragma endregion 

#pragma region PROTECTED CLASS METHODS ---------------------------------------------------------------------------------

void Body::updateShape()
{
	if (m_shape.getType() == Shape2DType::CIRCLE) {
		updateCircle();
	}
	else {
		updateBox();
	}
}
void Body::updateShape(float angle)
{
	if (angle == 0.0f) return;

	if (m_shape.getType() == Shape2DType::BOX)
		updateBox();

	m_shape.rotate(angle);
}
void Body::updateCircle()
{
	glm::vec2 center(0.0f, 0.0f);
	float farther = 0.0f, tmp;
	int i = 0;

	for (auto& p : m_parts){
		if (p.canCollide()) {
			i++;
			center += p.getShape().getCenter();
		}
	}
	center /= i;

	for (auto& p : m_parts){
		if (p.canCollide()) {
			tmp = p.getShape().getFartherDis(center);
			if (farther < tmp)
				farther = tmp;
		}
	}

	m_shape.setCircle(center.x, center.y, farther);
}

void Body::updateBox()
{
	float minX, minY, maxX, maxY;
	float minXX, minYY, maxXX, maxYY;
	m_parts[0].getShape().getBorders(minX, minY, maxX, maxY);

	for (uint16_t i = 1; i < m_parts.size(); i++) {
		if (m_parts[i].canCollide()) {
			m_parts[i].getShape().getBorders(minXX, minYY, maxXX, maxYY);
			if (minXX < minX) minX = minXX;
			if (minYY < minY) minY = minYY;
			if (maxXX > maxX) maxX = maxXX;
			if (maxYY > maxY) maxY = maxYY;
		}
	}
	m_shape.setBox(minX, minY, maxX, maxY);
}

void Body::move(unsigned int partIndex, glm::vec2 value)
{
	float orientation = getAngle() + m_orientation;
	float cosAngle = cos(orientation);
	float sinAngle = sin(orientation);

	float x = value.x * cosAngle - value.y * sinAngle;
	float y = value.x * sinAngle + value.y * cosAngle;

	incrPos(partIndex, glm::vec2(x, y));
}
void Body::move(unsigned int partIndex, const Move2D& m, glm::vec2 rotPoint)
{
	m_parts[partIndex].move(m, rotPoint);

	for (auto& j : m_parts[partIndex].m_joints) {
		move(m_joints[j].child, m, rotPoint);
		m_joints[j].update(m, rotPoint);
	}
}
void Body::move(const Move2D& m)
{
	if (m.a != 0.0f) {
		rotate(0, m.a);
	}
	incrPos(m.pos);
}
void Body::move(unsigned int jointIndex, float x, float y, float angle)
{
	Move2D m(x, y, angle);
	m_joints[jointIndex].incrValue(m);

	float orientation = m_orientation + m_joints[jointIndex].angle + getAngle();
	float cosAngle = cos(orientation);
	float sinAngle = sin(orientation);

	glm::vec2 parentScale = m_parts[m_joints[jointIndex].parent].getScale();
	float mx = m.pos.x * parentScale.x;
	float my = m.pos.y * parentScale.y;

	m.a = m.a;
	m.pos.x = mx * cosAngle - my * sinAngle;
	m.pos.y = mx * sinAngle + my * cosAngle;

	m_joints[jointIndex].point += m.pos;

	move(m_joints[jointIndex].child, m, m_joints[jointIndex].point);
}
void Body::move(unsigned int jointIndex, const MoveChange& mc)
{
	const bool hasScale = (mc.scale.x != 0.0f || mc.scale.y != 0.0f) &&
		(mc.angle == 0.0f || mc.scale.x == mc.scale.y);
	const bool hasMove = (mc.pos.x != 0.0f || mc.pos.y != 0.0f || mc.angle != 0.0f);

	if (mc.scale.x < 0.0f || mc.scale.y < 0.0f) {
		if (hasMove) move(jointIndex, mc.pos.x, mc.pos.y, mc.angle);
		if (hasScale) incrScale(m_joints[jointIndex].child, mc.scale);
	}
	else {
		if (hasScale) incrScale(m_joints[jointIndex].child, mc.scale);
		if (hasMove) move(jointIndex, mc.pos.x, mc.pos.y, mc.angle);
	}

	if (mc.color.r != 0.0f || mc.color.g != 0.0f || mc.color.b != 0.0f || mc.color.a != 0.0f) {
		m_parts[m_joints[jointIndex].child].incrColor(
			static_cast<int16_t>(mc.color.r),
			static_cast<int16_t>(mc.color.g),
			static_cast<int16_t>(mc.color.b),
			static_cast<int16_t>(mc.color.a));
	}
}

void Body::incrColor(unsigned int partIndex, int16_t r, int16_t g, int16_t b, int16_t a)
{
	m_parts[partIndex].incrColor(r, g, b, a);
}

void Body::incrColor(int16_t r, int16_t g, int16_t b, int16_t a)
{
	for (auto& p : m_parts) {
		p.incrColor(r, g, b, a);
	}
}

void Body::incrScale(unsigned int partIndex, glm::vec2 value)
{
	glm::vec2 newValue = (value / m_parts[partIndex].getScale()) + glm::vec2(1.0f);
	scale(partIndex, newValue);
}

void Body::incrScale(glm::vec2 value)
{
	if (!m_parts.empty()) {
		incrScale(0, value);
	}
}

void Body::rotate(unsigned int partIndex, float angle)
{
	if (m_parts[partIndex].m_parentJoint >= 0) {
		rotate(partIndex, angle, m_joints[m_parts[partIndex].m_parentJoint].point);
		m_joints[m_parts[partIndex].m_parentJoint].rotate(angle);
	}
	else {
		m_parts[partIndex].rotate(angle);

		for (auto& j : m_parts[partIndex].m_joints) {
			rotate(m_joints[j].child, angle, m_parts[partIndex].m_shape.getCenter());
			MathUtils::rotatePoint(m_joints[j].point, m_parts[partIndex].m_shape.getCenter(), angle);
		}
	}
}
void Body::rotate(unsigned int partIndex, float angle, glm::vec2 pos)
{
	m_parts[partIndex].rotate(angle, pos);

	for (auto& j : m_parts[partIndex].m_joints) {
		rotate(m_joints[j].child, angle, pos);
		MathUtils::rotatePoint(m_joints[j].point, pos, angle);
	}
}
void Body::scale(unsigned int partIndex, glm::vec2 value)
{
	glm::vec2 oldCenter = m_parts[partIndex].m_shape.getCenter();
	m_parts[partIndex].scale(value);

	if (m_parts[partIndex].m_parentJoint >= 0) {
		glm::vec2 pivot = m_joints[m_parts[partIndex].m_parentJoint].point;
		glm::vec2 offset = pivot - MathUtils::scale(pivot, oldCenter, value);
		m_parts[partIndex].incrPos(offset);

		for (auto& j : m_parts[partIndex].m_joints) {
			scale(m_joints[j].child, value, pivot);
			m_joints[j].point = MathUtils::scale(m_joints[j].point, pivot, value);
		}
	}
	else {
		for (auto& j : m_parts[partIndex].m_joints) {
			scale(m_joints[j].child, value, oldCenter);
			m_joints[j].point = MathUtils::scale(m_joints[j].point, oldCenter, value);
		}
	}
}
void Body::scale(unsigned int partIndex, glm::vec2 value, glm::vec2 pos)
{
	m_parts[partIndex].scale(value, pos);

	for (auto& j : m_parts[partIndex].m_joints) {
		scale(m_joints[j].child, value, pos);
		m_joints[j].point = MathUtils::scale(m_joints[j].point, pos, value);
	}
}
void Body::incrPos(unsigned int partIndex, glm::vec2 offset)
{
	m_parts[partIndex].incrPos(offset);

	if (m_parts[partIndex].m_parentJoint >= 0) {
		m_joints[m_parts[partIndex].m_parentJoint].point += offset;
	}

	for (auto& j : m_parts[partIndex].m_joints) {
		incrPos(m_joints[j].child, offset);
	}
}
void Body::setPos(unsigned int partIndex, glm::vec2 pos)
{
	glm::vec2 offset = m_parts[partIndex].getPos() - pos;
	incrPos(partIndex, offset);
}

void Body::setScale(unsigned int partIndex, glm::vec2 value)
{
	value = value / m_parts[partIndex].getScale();
	scale(partIndex, value);
}

void Body::setAngle(unsigned int partIndex, float angle)
{
	angle = angle - m_parts[partIndex].getAngle();
	rotate(partIndex, angle);
}

void Body::initAngle(unsigned int partIndex, float angle)
{
	m_parts[partIndex].rotate(angle);

	for (auto& j : m_parts[partIndex].m_joints) {
		initAngle(m_joints[j].child, angle, m_parts[partIndex].m_shape.getCenter());
	}
}
void Body::initAngle(unsigned int partIndex, float angle, glm::vec2 pos)
{
	m_parts[partIndex].rotate(angle, pos);

	for (auto& j : m_parts[partIndex].m_joints) {
		initAngle(m_joints[j].child, angle, pos);
	}
}
void Body::initScale(unsigned int partIndex, glm::vec2 scale)
{
	m_parts[partIndex].scale(scale);

	for (auto& j : m_parts[partIndex].m_joints) {
		initScale(m_joints[j].child, scale, m_parts[partIndex].m_shape.getCenter());
	}
}
void Body::initScale(unsigned int partIndex, glm::vec2 scale, glm::vec2 pos)
{
	m_parts[partIndex].scale(scale, pos);

	for (auto& j : m_parts[partIndex].m_joints) {
		initScale(m_joints[j].child, scale, pos);
	}
}
void Body::initPos(unsigned int partIndex, glm::vec2 pos)
{
	m_parts[partIndex].setPos(pos);
}
#pragma endregion 

#pragma region VIRTUAL PUBLIC METHODS ---------------------------------------------------------------------------------
void Body::draw(NS2::SpriteBatch& spriteBatch) const
{
	for (auto& p : m_parts) {
		p.draw(spriteBatch);
	}
}

void Body::drawDebug(NS2::DebugRenderer& debugRenderer, const NS2::ColorRGBA8& color) const
{
	if(m_parts.size() == 1) m_parts[0].drawDebug(debugRenderer, color);
	else m_shape.drawDebug(debugRenderer, color);
}

void Body::incrPos(glm::vec2 offset)
{
	if (!m_parts.empty()) {
		incrPos(0, offset);
	}
	m_shape.incrPos(offset);
}

void Body::rotate(float angle)
{
	if (angle == 0.0f) return;

	if (!m_parts.empty()) {
		rotate(0, angle);

		if (m_shape.getType() == Shape2DType::BOX)
			updateBox();
		else
			m_shape.rotate(angle, m_parts[0].getShape().getCenter());
	}
	else {
		m_shape.rotate(angle);
	}
}

void Body::rotate(float angle, glm::vec2 pos)
{
	if (angle == 0.0f) return;

	if (!m_parts.empty()) {
		rotate(0, angle, pos);

		if (m_shape.getType() == Shape2DType::BOX)
			updateBox();
		else
			m_shape.rotate(angle, pos);
	}
	else {
		m_shape.rotate(angle, pos);
	}
}

void Body::scale(glm::vec2 value)
{
	if (!m_parts.empty()) {
		scale(0, value);
		m_shape.scale(value, m_parts[0].getShape().getCenter());
	}
	else {
		m_shape.scale(value);
	}
}

const Shape2D* Body::isInsideBody(const glm::vec2& p) const
{
	for (auto& bp : m_parts) {
		if (MathUtils::isPointInsideShape(p, bp.getShape()))
			return &bp.getShape();
	}
	return nullptr;
}

#pragma endregion 



