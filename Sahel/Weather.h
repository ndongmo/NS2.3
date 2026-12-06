/*!
* \file Weather.h
* \brief Manages the weather of the world.
* \author Ndongmo Silatsa Fabrice
* \date 21-05-2017
* \version 2.0
*/

#pragma once

#include "Types.h"

#include <CoreTypes.h>

class ObjectLoader;
class ObjectSaver;
class LevelEditor;
class Level;

class Weather
{
	friend ObjectLoader;
	friend ObjectSaver;
	friend LevelEditor;

public:
	Weather();
	/*!
	* \brief Initializes weather parameters.
	*/
	void init(Level& level);
	/*!
	* \brief Update the weather.
	* \param deltatime : elapsed time since last update
	*/
	void update(float deltaTime);
	/*!
	* \brief Update ambient using the current time.
	*/
	void timeToAmbient();
	/*!
	* \brief Get the current time as string.
	*/
	std::string getStrTime();

	/* GETTERS */
	const glm::vec3& getAmbient() const { return m_ambient; }
	bool isDynamic() const { return m_dynamic; }
	float getTime() const { return m_time; }

	/* SETTERS */
	void setAmbient(const glm::vec3& ambient) { m_ambient = ambient; }
	void setDynamic(bool dynamic) { m_dynamic = dynamic; }
	void setTime(float time) { m_time = time; }

private:
	float m_elapsedTime = 0.0f;
	float m_time = 0.0f;
	bool m_dynamic = false;
	glm::vec3 m_ambient = { 1.0f, 1.0f, 1.0f };
};

