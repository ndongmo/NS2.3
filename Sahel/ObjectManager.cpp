#include "ObjectManager.h"
#include "PathHelper.h"
#include "Part.h"
#include "Shape2D.h"
#include "Body.h"
#include "Types.h"
#include <IOManager.h>
#include <fstream>
#include <iostream>
#include <regex>

ObjectManager::ObjectManager(NS2::ResourceManager& rsrcManager)
    : m_loader(rsrcManager, *this)
{
}
