/*!
 * \file ObjectSaver.h
 * \brief Object saver. It saves game objects to json files.
 * \author Ndongmo Silatsa Fabrice
 * \date 28-08-2026
 * \version 1.0
 */

#pragma once

#include <nlohmann/json.hpp>

class Shape2D;
class Part;
class Body;
class Light;
class Sprite;
class Tile;
class Entity;
class Level;
class Emitter;
class AnimClip;
class PartClip;
class IComponent;

namespace NS2 {
    class TileSheet;
}

using json = nlohmann::json;

class ObjectSaver {
public:
	static json save(const Level& l);
	static json save(const Entity& e);
	static json save(const Tile& t);
	static json save(const Light& l);
    static json save(const Sprite& s);
    static json save(const Body& b);
    static json save(const Part& bp);
    static json save(const Emitter& e);
    static json save(const AnimClip& ac);
	static json save(const PartClip& pac);

private:
    /** Helper save methods **/
    static json save(const Shape2D& s);
    static json save(const NS2::TileSheet& ts);
    static json saveComponent(const IComponent& c);
};
