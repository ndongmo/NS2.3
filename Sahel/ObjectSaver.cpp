#include "ObjectSaver.h"
#include "JsonSerialization.h"
#include  "IComponent.h"
#include "Shape2D.h"
#include "Part.h"
#include "Body.h"
#include "Light.h"
#include "Sprite.h"
#include "Tile.h"
#include "Entity.h"
#include "Particle.h"
#include "PartClip.h"
#include "BodyClip.h"
#include "TransitionClip.h"
#include "Level.h"
#include <TileSheet.h>
#include <fstream>

json ObjectSaver::save(const Level& l)
{
    json j;
	j["path"] = l.m_path;
	j["name"] = l.m_name;
    j["width"] = l.m_tileGrid.getWidth();
    j["height"] = l.m_tileGrid.getHeight();
    j["w_time"] = l.m_weather.getTime();
    j["w_ambient"] = l.m_weather.getAmbient();
    j["w_dynamic"] = l.m_weather.isDynamic();
	
	for (const auto& tile : l.m_tileGrid.getTiles()) {
		json tileJson;
		tileJson["path"] = tile->getPath();
		tileJson["x"] = tile->getPosX();
		tileJson["y"] = tile->getPosY();
		tileJson["width"] = tile->getTexWidth();
		tileJson["height"] = tile->getTexHeight();
		j["tiles"].push_back(tileJson);
	}
	for (const auto& light : l.m_lights) {
		json obj = saveComponent(*light);
        obj["active"] = light->m_active;
		j["lights"].push_back(obj);
	}
    for (const auto& sprite : l.m_sprites) {
        json obj = saveComponent(*sprite);
        j["sprites"].push_back(obj);
    }
    for (const auto& emitter : l.m_emitters) {
        json obj = saveComponent(*emitter);
        obj["pos"] = emitter->pos;
        obj["size"] = emitter->sizeRange;
        j["emitters"].push_back(obj);
    }
    return j;
}

json ObjectSaver::save(const Entity& e)
{
    json j;
    j["path"] = e.m_path;
    j["name"] = e.m_name;
    j["active"] = e.m_active;
    j["collide"] = e.m_collide;
    j["interact"] = e.m_interact;
    j["state"] = e.m_state;
    j["filter"] = e.m_filter;
    j["body"] = e.m_body.getPath();
    return j;
}

json ObjectSaver::save(const Tile& t)
{
    json j;
    j["path"] = t.m_path;
    j["material"] = t.m_material;
    j["color"] = t.m_color;
    j["texture"] = t.m_texture->filePath;
    return j;
}

json ObjectSaver::save(const Light& l)
{
    json j;
    j["path"] = l.m_path;
    j["sheet"] = save(l.m_sheet);
    j["dims"] = l.m_shape.getDims();
    return j;
}

json ObjectSaver::save(const Sprite& s)
{
    json j;
    j["path"] = s.m_path;
    j["sheet"] = save(s.m_sheet);
    j["dims"] = s.m_shape.getDims();
    return j;
}

json ObjectSaver::save(const Body& b)
{
    json j;
	j["type"] = b.m_type; 
    j["path"] = b.m_path;
    j["material"] = b.m_material;
    j["mass"] = b.m_mass;
    j["aspeed"] = b.m_angularSpeed;
    j["shape"] = b.m_shape.getType();
    j["joints"] = b.m_joints;
    j["nb_parts"] = b.m_parts.size();

    for (const auto& p : b.m_parts) {
        json jj;
        jj["index"] = p.m_index;
        jj["path"] = p.getPath();
        j["parts_path"].push_back(jj);

    }
    for (const auto& p : b.m_parts) {
        json jj;
        jj["index"] = p.m_index;
        jj["angle"] = p.getAngle();
        jj["scale"] = p.getScale();
        jj["pos"] = p.getPos();

        j["parts_transform"].push_back(jj);
    }

    return j;
}

json ObjectSaver::save(const Part& bp)
{
    json j;
	j["type"] = bp.m_type; 
    j["index"] = bp.m_index;
    j["opposite_part"] = bp.m_oppositePart;
    j["parent_joint"] = bp.m_parentJoint;
    j["child_joints"] = bp.m_joints;
    j["collide"] = bp.m_collide;
	j["scalable"] = bp.m_scalable;
	j["hidden"] = bp.m_hidden;
	j["material"] = bp.m_material; 
	j["path"] = bp.m_path;
	j["sprite"] = save(bp.m_sprite);
	j["shape"] = save(bp.m_shape);
	j["drawshape"] = save(bp.m_drawShape);
	return j;
}

json ObjectSaver::save(const Emitter& e)
{
    json j;
    j["light"] = e.light;
    j["texDims"] = e.texDims;
    j["depth"] = e.depthRange;
    j["life"] = e.life;
    j["emitLife"] = e.emitLife;
    j["emitStep"] = e.emitStep;
    j["emitRange"] = e.emitRange;
    j["angleFlow"] = e.angleFlow;
    j["angle"] = e.angle;
    j["size"] = e.sizeRange;
    j["velX"] = e.velXRange;
    j["velY"] = e.velYRange;
    j["startColor"] = e.startColor;
    j["endColor"] = e.endColor;
    j["path"] = e.m_path;
    j["texture"] = (e.texture != nullptr) ? e.texture->filePath : "";
    return j;
}

json ObjectSaver::save(const AnimClip& ac)
{
    json j;
    j["path"] = ac.m_path;
    j["back"] = ac.m_back;
    j["alternate"] = ac.m_alternate;
    j["repeat"] = ac.m_repeat;

    for (const auto& m : ac.m_moves) {
        json jj;
        jj["back"] = m.back;
        jj["circular"] = m.circular;
        jj["oriented"] = m.oriented;
        jj["repeat"] = m.repeat;
        jj["duration"] = m.duration;
        jj["backDuration"] = m.backDuration;

        for (const auto& t : m.tracks) {
            json jtt;
            jtt["id"] = t.id;
            jtt["startTime"] = t.startTime;
            jtt["startBackTime"] = t.startBackTime;
            jtt["duration"] = t.duration;
            jtt["backDuration"] = t.backDuration;
            jtt["target"] = t.target;
            jj["tracks"].push_back(jtt);
        }
        j["moves"].push_back(jj);
    }

    return j;
}

json ObjectSaver::save(const PartClip& pac)
{
	json j = save(static_cast<const AnimClip&>(pac));
	j["blocking"] = pac.m_blocking; 
	j["backDuration"] = pac.m_backDuration;
	j["bodyType"] = pac.m_bodyType;
	j["rightAnim"] = pac.m_rightAnim;
	return j;
}

json ObjectSaver::save(const Shape2D& s)
{
    json j;
    j["type"] = s.m_type;
    j["angle"] = s.m_angle;
    j["scale"] = s.m_scale;
    j["center"] = s.m_center;
    j["dim"] = s.m_dimensions;
    j["points"] = s.m_points;
    return j;
}

json ObjectSaver::save(const NS2::TileSheet& ts)
{
    json j;
    j["texture"] = (ts.texture != nullptr) ? ts.texture->filePath : "";
    j["color"] = ts.color;
    j["dims"] = ts.getDims();
    j["invs"] = { ts.getInvX(), ts.getInvY() };
    j["depth"] = static_cast<unsigned int>(ts.depth); // Keep casting to avoid ASCII conversion
    return j;
}

json ObjectSaver::saveComponent(const IComponent& c)
{
    json j;
    j["index"] = c.m_index;
    j["path"] = c.getPath();
    if (c.getIBody() != nullptr) {
        j["pos"] = c.getIBody()->getPos();
        j["scale"] = c.getIBody()->getScale();
        j["angle"] = c.getIBody()->getAngle();
    }
    return j;
}