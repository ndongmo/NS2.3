/*!
 * \file Level.h
 * \brief Central world container managing game entity lifecycles, packed storage layout, and physics synchronizations.
 * \author Ndongmo Silatsa Fabrice
 * \date 28-08-2026
 * \version 1.0
 */

#pragma once

#include <vector>
#include <memory>
#include <string>
#include <glm/glm.hpp>

#include "IComponent.h"
#include "TileGrid.h"
#include "Weather.h"
#include "ParticleEngine.h"
#include "FontParticlePool.h"
#include "SpriteParticlePool.h"
#include "EmitterParticlePool.h"

class ObjectLoader;
class ObjectSaver;
class LevelEditor;
class Entity;
class Light;
class Sprite;
class Emitter;

namespace NS2 {
    class ResourceManager;
}

class Level : public IComponent
{
    friend ObjectLoader;
	friend ObjectSaver;
    friend LevelEditor;

public:
    /*!
     * \brief Constructs a new level sandbox.
     */
    Level();

    /*!
     * \brief Destructor cleans up all entities and explicitly unbinds related Box3D bodies.
     */
    ~Level();

    // Prevent accidental duplicating or copying of unique simulation instances
    Level(const Level&) = delete;
    Level& operator=(const Level&) = delete;

    // Allow safely transferring ownership of the level state container
    Level(Level&&) noexcept = default;
    Level& operator=(Level&&) noexcept = default;

    void init(int width, int height, NS2::ResourceManager& rsceMan);
    void clear();
    void update(float deltaTime);

    /** SETTERS */
    void setAmbient(const glm::vec3& color) { m_weather.setAmbient(color); }

    /** ACCESSORS */
    const std::string& getName() const { return m_name; }
    const glm::vec3& getAmbient() const { return m_weather.getAmbient(); }
    const std::vector<std::unique_ptr<Entity>>& getEntities() const { return m_entities; }
	const std::vector<std::unique_ptr<Light>>& getLights() const { return m_lights; }
    const std::vector<std::unique_ptr<Sprite>>& getSprites() const { return m_sprites; }
    const std::vector<std::unique_ptr<Emitter>>& getEmitters() const { return m_emitters; }
    const TileGrid& getTileGrid() const { return m_tileGrid; }
    const Weather& getWeather() const { return m_weather; }
    const ParticleEngine& getParticleEng() const { return m_particleEng; }
    const ParticleEngine& getParticleEngLight() const { return m_particleEngLight; }

private:
    std::string m_name;                                      
    std::vector<std::unique_ptr<Entity>> m_entities;            /* Level's entities */
    std::vector<std::unique_ptr<Light>> m_lights;               /* Level's dynamic lights */
    std::vector<std::unique_ptr<Sprite>> m_sprites;             /* Level's sprites */
    std::vector<std::unique_ptr<Emitter>> m_emitters;           /* Level's emitters */
	TileGrid m_tileGrid;                                        /* Level's tile grid */
    Weather m_weather; 
    ParticleEngine m_particleEng;
    ParticleEngine m_particleEngLight;
    FontParticlePool m_fontParticle;
    SpriteParticlePool m_spriteParticle;
    EmitterParticlePool m_emitterParticle;
    SpriteParticlePool m_spriteParticleLight;
    EmitterParticlePool m_emitterParticleLight;

    /** GENERIC COMPONENT HELPER METHODS */

public:
    template <typename T>
    std::vector<std::unique_ptr<T>>& getComponents() {
        return getVectorImpl<T>(*this);
    }

    template <typename T>
    const std::vector<std::unique_ptr<T>>& getComponents() const {
        return getVectorImpl<T>(*this);
    }

    template <std::derived_from<IComponent> T>
    T& createComponent(const T* from = nullptr) {
        auto& components = getComponents<T>();
        auto newComp = from != nullptr ? std::make_unique<T>(*from) : std::make_unique<T>();
        int assignedIndex = static_cast<int>(components.size());

        newComp->setIndex(assignedIndex);

        T& ref = *newComp.get();
        components.push_back(std::move(newComp));

        return ref;
    }

    template <std::derived_from<IComponent> T>
    bool destroyComponent(int index) {
        auto& components = getComponents<T>();
        if (index < 0 || index >= static_cast<int>(components.size())) {
            return false;
        }

        int lastIndex = static_cast<int>(components.size()) - 1;

        if (index != lastIndex) {
            components[index] = std::move(components[lastIndex]);
            components[index]->setIndex(index);
        }
        components.pop_back();

        return true;
    }

    template <std::derived_from<IComponent> T>
    T* findComponent(int index) const {
        const auto& components = getComponents<T>();
        if (index < 0 || index >= static_cast<int>(components.size())) {
            return nullptr;
        }
        return components[index].get();
    }

private:
    template <typename T, typename Self>
    static auto& getVectorImpl(Self& self) {
        if constexpr (std::is_same_v<T, Entity>) {
            return self.m_entities;
        }
        else if constexpr (std::is_same_v<T, Light>) {
            return self.m_lights;
        }
        else if constexpr (std::is_same_v<T, Sprite>) {
            return self.m_sprites;
        }
        else if constexpr (std::is_same_v<T, Emitter>) {
            return self.m_emitters;
        }
        else {
            static_assert(sizeof(T) == 0, "Unsupported type for Level::getVector<T>()");
        }
    }
};
