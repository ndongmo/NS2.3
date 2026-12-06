/**
* @file Light.h
* @brief Structural definition for dynamic light.
* @author Ndongmo Silatsa Fabrice
*/

#pragma once

#include "Sprite.h"

#include <ctime>
#include <random>

class ObjectLoader;
class ObjectSaver;
class LightEditor;

class Light : public Sprite
{
	friend ObjectLoader;
	friend ObjectSaver;
	friend LightEditor;

public:
	Light();

	virtual void draw(NS2::SpriteBatch& spriteBatch) const override;

	/* SETTERS */
	void setBrokenPercent(int percent) { m_brokenPercent = percent; }
	void setActive(bool active) { m_active = active; }

	/* GETTERS */
	int getBrokenPercent() const { return m_brokenPercent; }
	bool isActive() const { return m_active; }

private:
	bool m_active = true;
	int m_brokenPercent = 0;

	static std::mt19937 m_rand;
	static std::uniform_int_distribution<int> m_randPercent;
};
