#include "ObjectLoader.h"
#include "ObjectManager.h"
#include "JsonSerialization.h"
#include "Shape2D.h"
#include "Part.h"
#include "Body.h"
#include "Tile.h"
#include "Light.h"
#include "Entity.h"
#include "Particle.h"
#include "PartClip.h"
#include "BodyClip.h"
#include "TransitionClip.h"
#include "Level.h"
#include <Logger.h>
#include <TileSheet.h>
#include <ResourceManager.h>

ObjectLoader::ObjectLoader(NS2::ResourceManager& rsrcManager, ObjectManager& objManager)
    : m_rsrcManager(rsrcManager), m_objManager(objManager)
{
}

bool ObjectLoader::load(const json& j, Level& l)
{
	try {
		l.clear();

		l.m_name = j.at("name").get<std::string>();
		l.m_path = j.at("path").get<std::string>();

		int width = j.at("width").get<int>();
		int height = j.at("height").get<int>();
		l.init(width, height, m_rsrcManager);
		
		l.m_weather.setTime(j.at("w_time").get<float>());
		l.m_weather.setDynamic(j.at("w_dynamic").get<bool>());
		l.m_weather.setAmbient(j.at("w_ambient").get<glm::vec3>());

		for (const auto& tile : j.value("tiles", json::array())) {
			std::unique_ptr<Tile> t = m_objManager.loadUnique<Tile>(tile.at("path").get<std::string>());
			t->setPosX(tile.at("x").get<int>());
			t->setPosY(tile.at("y").get<int>());
			t->setTexWidth(tile.at("width").get<int>());
			t->setTexHeight(tile.at("height").get<int>());
			l.m_tileGrid.addTile(std::move(t));
		}
		for (const auto& light : j.value("lights", json::array())) {
			Light& obj = loadComponent<Light>(light, l);
			obj.m_active = light.value("active", obj.m_active);
		}
		for (const auto& sprite : j.value("sprites", json::array())) {
			loadComponent<Sprite>(sprite, l);
		}
		for (const auto& emitter : j.value("emitters", json::array())) {
			Emitter& obj = loadComponent<Emitter>(emitter, l);
			obj.pos = emitter.at("pos").get<glm::vec2>();
			obj.sizeRange = emitter.at("size").get<glm::vec2>();
		}

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Level]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Entity& e)
{
	try {
		e.m_path = j.at("path").get<std::string>();
		e.m_name = j.at("name").get<std::string>();
		e.m_active = j.at("active").get<bool>();
		e.m_collide = j.at("collide").get<bool>();
		e.m_interact = j.at("interact").get<bool>();
		e.m_state = j.at("state").get<EntityState>();
		e.m_filter = j.at("filter").get<long>();
		m_objManager.loadUnique(j.at("body").get<std::string>(), e.m_body);

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Entity]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Light& l)
{
	try {
		glm::vec2 dims = j.at("dims").get<glm::vec2>();
		l.m_path = j.at("path").get<std::string>();
		l.m_shape.initRotatedBox(0.0f, 0.0f, dims.x, dims.y, 0.0f);
		load(j.at("sheet"), l.m_sheet);

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Light]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Sprite& s)
{
	try {
		glm::vec2 dims = j.at("dims").get<glm::vec2>();
		s.m_path = j.at("path").get<std::string>();
		s.m_shape.initRotatedBox(0.0f, 0.0f, dims.x, dims.y, 0.0f);
		load(j.at("sheet"), s.m_sheet);

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Light]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Tile& t)
{
	try {
		t.m_path = j.at("path").get<std::string>();
		t.m_material = j.at("material").get<MaterialType>();
		t.m_color = j.at("color").get<NS2::ColorRGBA8>();
		t.m_texture = m_rsrcManager.getTexture(j.at("texture").get<std::string>());

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Tile]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Body& b)
{
	try {
		b.m_type = j.at("type").get<BodyType>();
		b.m_path = j.at("path").get<std::string>();
		b.m_material = j.at("material").get<MaterialType>();
		b.m_mass = j.at("mass").get<float>();
		b.m_angularSpeed = j.at("aspeed").get<float>();
		b.m_joints = j.at("joints").get<std::vector<Joint2D>>();
		b.m_shape.init(j.at("shape").get<Shape2DType>());

		// load all body parts
		int nbParts = j.at("nb_parts").get<int>();
		b.m_parts.clear();
		b.m_parts.resize(nbParts);
		for (const auto& part : j.at("parts_path")) {
			unsigned int index = part.at("index").get<unsigned int>();
			std::string path = part.at("path").get<std::string>();
			if (!path.empty()) {
				m_objManager.loadUnique(path, b.m_parts[index]);
			}
		}

		// finally, update the part transformation
		for (const auto& part : j.at("parts_transform")) {
			// order is important!!!
			unsigned int index = part.at("index").get<unsigned int>();
			b.initScale(index, part.at("scale").get<glm::vec2>());
			b.initAngle(index, part.at("angle").get<float>());
			b.initPos(index, part.at("pos").get<glm::vec2>());
		}

		b.updateShape(); // update the body shape after all parts are loaded and transformed

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Body]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Part& bp)
{
	try {
		bp.m_type = j.at("type").get<PartType>();
		bp.m_index = j.at("index").get<int>();
		bp.m_oppositePart = j.at("opposite_part").get<int>();
		bp.m_parentJoint = j.at("parent_joint").get<int>();
		bp.m_joints = j.at("child_joints").get<std::vector<unsigned int>>();
		bp.m_collide = j.at("collide").get<bool>();
		bp.m_scalable = j.at("scalable").get<bool>();
		bp.m_hidden = j.at("hidden").get<bool>();
		bp.m_material = j.at("material").get<MaterialType>();
		bp.m_path = j.at("path").get<std::string>();

		load(j.at("sprite"), bp.m_sprite);
		load(j.at("shape"), bp.m_shape);
		load(j.at("drawshape"), bp.m_drawShape);

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[BodyPart]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Joint2D& j2d)
{
	try {
		j2d.index = j.at("index").get<unsigned int>();
		j2d.parent = j.at("parent").get<unsigned int>();
		j2d.child = j.at("son").get<unsigned int>();
		j2d.point = j.at("point").get<glm::vec2>();
		j2d.lower = j.at("lower").get<Move2D>();
		j2d.upper = j.at("upper").get<Move2D>();

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[Joint2D]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Shape2D& s)
{
	try {
		s.m_type = j.at("type").get<Shape2DType>();
		s.m_angle = j.at("angle").get<float>();
		s.m_scale = j.at("scale").get<glm::vec2>();
		s.m_center = j.at("center").get<glm::vec2>();
		s.m_dimensions = j.at("dim").get<glm::vec2>();
		s.m_points = j.at("points").get<std::vector<glm::vec2>>();

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[TileSheet]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, NS2::TileSheet& ts)
{
	try {
		std::string path = j.at("texture").get<std::string>();
		NS2::GLTexture* texture = nullptr;
		if (!path.empty()) {
			texture = m_rsrcManager.getTexture(path);
		}
		ts.init(
			texture,
			j.at("color").get<NS2::ColorRGBA8>(),
			j.at("dims").get<glm::ivec2>(),
			j.at("invs").at(0).get<bool>(),
			j.at("invs").at(1).get<bool>(),
			j.at("depth").get<unsigned int>()
		);

		return true;
	} catch (const std::exception& e) {
		logE << "ObjectLoader[TileSheet]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, Emitter& e)
{
	try {
		std::string path = j.at("texture").get<std::string>();
		e.texture = nullptr;
		if (!path.empty()) {
			e.texture = m_rsrcManager.getTexture(path);
		}
		e.light = j.at("light").get<bool>();
		e.angle = j.at("angle").get<float>();
		e.life = j.at("life").get<float>();
		e.angleFlow = j.at("angleFlow").get<float>();
		e.emitLife = j.at("emitLife").get<float>();
		e.emitStep = j.at("emitStep").get<float>();
		e.texDims = j.at("texDims").get<glm::ivec2>();
		e.depthRange = j.at("depth").get<glm::ivec2>();
		e.emitRange = j.at("emitRange").get<glm::ivec2>();
		e.sizeRange = j.at("size").get<glm::vec2>();
		e.velXRange = j.at("velX").get<glm::vec2>();
		e.velYRange = j.at("velY").get<glm::vec2>();
		e.startColor = j.at("startColor").get<NS2::ColorRGBA8>();
		e.endColor = j.at("endColor").get<NS2::ColorRGBA8>();
		e.m_path = j.at("path").get<std::string>();

		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[TileSheet]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

bool ObjectLoader::load(const json& j, AnimClip& ac)
{
	ac.m_path = j.at("path").get<std::string>();
	ac.m_back = j.at("back").get<bool>();
	ac.m_repeat = j.at("repeat").get<int>();
	ac.m_alternate = j.at("alternate").get<bool>();

	for (const auto& move : j.value("moves", json::array())) {
		StepData step;
		step.back = move.at("back").get<bool>();
		step.circular = move.at("circular").get<bool>();
		step.oriented = move.at("oriented").get<bool>();
		step.repeat = move.at("repeat").get<int>();
		step.duration = move.at("duration").get<float>();
		step.backDuration = move.at("backDuration").get<float>();
		for (const auto& track : move.value("tracks", json::array())) {
			TrackData t;
			t.id = track.at("id").get<int16_t>();
			t.startTime = track.at("startTime").get<float>();
			t.startBackTime = track.at("startBackTime").get<float>();
			t.duration = track.at("duration").get<float>();
			t.backDuration = track.at("backDuration").get<float>();
			t.target = track.at("target").get<MoveChange>();
			step.tracks.push_back(t);
		}
		ac.m_moves.push_back(step);
	}

	return true;
}

bool ObjectLoader::load(const json& j, PartClip& pac)
{
	try {
		load(j, static_cast<AnimClip&>(pac));
		pac.m_blocking = j.at("blocking").get<bool>();
		pac.m_backDuration = j.at("backDuration").get<float>();
		pac.m_bodyType = j.at("bodyType").get<BodyType>();
		pac.m_rightAnim = j.at("rightAnim").get<bool>();
		return true;
	}
	catch (const std::exception& e) {
		logE << "ObjectLoader[PartClip]: " << e.what() << "\n" << j.dump(4) << std::endl;
	}
	return false;
}

template <std::derived_from<IComponent> T>
T& ObjectLoader::loadComponent(const json& j, Level& l) {
	int index = j.at("index").get<int>();
	T& obj = l.createComponent<T>();

	assert(obj.m_index == index);
	m_objManager.loadUnique<T>(j.at("path").get<std::string>(), obj);

	obj.m_index = index;

	if (obj.getIBody() != nullptr) { //the order is important!
		obj.getIBody()->scale(j.at("scale").get<glm::vec2>());
		obj.getIBody()->rotate(j.at("angle").get<float>());
		obj.getIBody()->setPos(j.at("pos").get<glm::vec2>());
	}

	return obj;
}

// Explicitly instantiate for each component type used in ObjectLoader.cpp:
template Entity& ObjectLoader::loadComponent<Entity>(const json&, Level&);
template Light& ObjectLoader::loadComponent<Light>(const json&, Level&);
template Sprite& ObjectLoader::loadComponent<Sprite>(const json&, Level&);
template Emitter& ObjectLoader::loadComponent<Emitter>(const json&, Level&);