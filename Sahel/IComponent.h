/*!
* \file IComponent.h
* \brief Generic component interface.
* \author Ndongmo Silatsa Fabrice
* \date 16-05-2017
* \version 2.0
*/

#pragma once

#include "IDraw.h"
#include "ITransform.h"
#include <string>

class LevelEditor;
class ObjectSaver;
class ObjectLoader;

class IComponent : public IDraw
{
	friend LevelEditor;
	friend ObjectSaver;
	friend ObjectLoader;

public:
	virtual ~IComponent() = default;

	virtual const ITransform* getIBody() const { return nullptr; }

	/* SETTERS */
	void setIndex(int index) { m_index = index; }
	void setPath(std::string path) { m_path = path; }

	/* GETTERS */
	int getIndex() { return m_index; }
	std::string getPath() const { return m_path; }

protected:
	virtual ITransform* getIBody() { return nullptr; }

	int m_index = -1;
	std::string m_path;			/* File path */
};

