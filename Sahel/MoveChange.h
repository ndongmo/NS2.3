/*!
* \file MoveChange.h
* \brief A single change animation.
* \author Ndongmo Silatsa F.
* \date 22-01-2022
* \version 1.0
*/

#pragma once

#include <glm\glm.hpp>

struct MoveChange
{
	/*!
	* \brief MoveChange empty constructor.
	*/
	MoveChange() {}
	/*!
	* \brief MoveChange constructor.
	*/
	MoveChange(float angle, glm::vec2 pos, glm::vec2 scale, glm::vec4 color) :
		pos(pos), angle(angle), scale(scale), color(color)
	{}

	/*!
	 * \brief Resets move values.
	 */
	void reset() { 
		pos.x = pos.y = angle = scale.x = scale.y = 0.0f;
		color.r = color.g = color.b = color.a = 0.0f;
	}
	/*!
	 * \brief Check if the current Move is null.
	 */
	bool isNull() const
	{
		return pos.x == 0.0f && pos.y == 0.0f && angle == 0.0f &&
			scale.x == 0.0f && scale.y == 0.0f &&
			color.r == 0.0f && color.g == 0.0f && color.b == 0.0f && color.a == 0.0f;
	}
	bool isColorNull() const
	{
		return color.r == 0.0f && color.g == 0.0f && color.b == 0.0f && color.a == 0.0f;
	}
	/*!
	 * \brief Negate all values.
	 */
	void negate()
	{
		pos = -pos;
		angle = -angle;
		scale = -scale;
		color = -color;
	}

	bool operator == (const MoveChange& m)
	{
		return pos == m.pos && angle == m.angle && 
			scale == m.scale && color == m.color;
	}
	bool operator != (const MoveChange& m)
	{
		return pos != m.pos || angle != m.angle ||
			scale != m.scale || color != m.color;
	}

	void operator /= (const MoveChange& m)
	{
		pos /= m.pos; angle /= m.angle;
		scale /= m.scale; color /= m.color;
	}
	void operator *= (const MoveChange& m)
	{
		pos *= m.pos; angle *= m.angle;
		scale *= m.scale; color *= m.color;
	}
	void operator -= (const MoveChange& m)
	{
		pos -= m.pos; angle -= m.angle;
		scale -= m.scale; color -= m.color;
	}
	void operator += (const MoveChange& m)
	{
		pos += m.pos; angle += m.angle;
		scale += m.scale; color += m.color;
	}

	MoveChange operator + (float i) const
	{
		return MoveChange(angle + i, pos + i, scale + i, color + i);
	}
	MoveChange operator - (float i) const
	{
		return MoveChange(angle - i, pos - i, scale - i, color - i);
	}
	MoveChange operator * (float i) const
	{
		return MoveChange(angle * i, pos * i, scale * i, color * i);
	}
	MoveChange operator / (float i) const
	{
		return MoveChange(angle / i, pos / i, scale / i, color / i);
	}
	MoveChange operator + (const MoveChange& m) const
	{
		return MoveChange(angle + m.angle, pos + m.pos, scale + m.scale, color + m.color);
	}
	MoveChange operator - (const MoveChange& m) const
	{
		return MoveChange(angle - m.angle, pos - m.pos, scale - m.scale, color - m.color);
	}
	MoveChange operator - () const // unary minus
	{
		return MoveChange(-angle, -pos, -scale, -color);
	}
	MoveChange operator * (const MoveChange& m) const
	{
		return MoveChange(angle * m.angle, pos * m.pos, scale * m.scale, color * m.color);
	}
	MoveChange operator / (const MoveChange& m) const
	{
		return MoveChange(angle / m.angle, pos / m.pos, scale / m.scale, color / m.color);
	}

	float angle = 0.0f;							/* Angle */
	glm::vec2 pos { 0.0f, 0.0f };				/* Coordinate x and y */
	glm::vec2 scale{ 0.0f, 0.0f };				/* Scale x and y */
	glm::vec4 color{ 0.0f, 0.0f, 0.0f, 0.0f };	/* Color RGBA */
};