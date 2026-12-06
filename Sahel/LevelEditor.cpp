#include "LevelEditor.h"
#include "EditorGui.h"
#include "PathHelper.h"
#include "ObjectManager.h"
#include "TileRenderer.h"
#include "LightRenderer.h"
#include "EntityRenderer.h"
#include "Tile.h"
#include "Light.h"
#include "Sprite.h"
#include "Particle.h"
#include "MathUtils.h"

LevelEditor::LevelEditor(EditorGui& parent) :
	AbstractEditor(parent, m_level)
{}

bool LevelEditor::create(const std::string& path, unsigned int type)
{
	m_level.init(100, 100, m_parent.getResourceManager());
	m_level.setPath(path);
	return true;
}

void LevelEditor::update()
{
	m_selectedTypeIndex = -1;
	m_selectedObjectIndex = -1;
	m_selectedObject = nullptr;
	m_parent.setCameraScale(0.5f);
	m_parent.setCameraPos(glm::vec2(
		m_level.getTileGrid().getWidth() * TILESIZE * 0.5f,
		m_level.getTileGrid().getHeight() * TILESIZE * 0.5f
	));
}

void LevelEditor::onDraw()
{
	/* Creation Objects Group */
	if (!m_parent.isActiveTool(ToolType::PLACE)) ImGui::BeginDisabled();
	if (ImGui::BeginChild("Objects", ImVec2(140.0f, 200.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Objects");
		
		std::string previewText = "-- Select Type --";
		if (m_selectedTypeIndex >= 0 && m_selectedTypeIndex < GameType::TYPE_COUNT) {
			previewText = TypeHelper::gameTypes[m_selectedTypeIndex];
		}
		ImGui::SetNextItemWidth(-1.0f);
		if (ImGui::BeginCombo("##HideTypes", previewText.c_str())) {
			for (const auto& [typeKey, typeName] : m_parent.getTypes()) {
				if (typeKey == GameType::TYPE_TILE || typeKey == GameType::TYPE_SPRITE || 
					typeKey == GameType::TYPE_LIGHT || typeKey == GameType::TYPE_EMITTER) {
					bool isSelected = m_selectedTypeIndex == typeKey;
					if (ImGui::Selectable(typeName.c_str(), isSelected) && !isSelected) {
						m_selectedTypeIndex = typeKey;
						m_selectedObjectIndex = -1;
						m_selectedObject = nullptr;
					}
					if (isSelected) {
						ImGui::SetItemDefaultFocus();
					}
				}
			}
			ImGui::EndCombo();
		}
		if (m_selectedTypeIndex >= 0) {
			if (m_parent.drawObjects(m_selectedTypeIndex, m_selectedObjectIndex, m_selectedObjectIndex)) {
				m_selectedObject = m_parent.loadObject(m_selectedTypeIndex, m_selectedObjectIndex);
			}
		}
		else {
			ImGui::TextDisabled("Object to place.");
		}
	}
	ImGui::EndChild();
	if (!m_parent.isActiveTool(ToolType::PLACE)) ImGui::EndDisabled();
	ImGui::SameLine();
	/* Creation Level properties Group */
	if (ImGui::BeginChild("Level properties", ImVec2(-1.0f, 200.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Level properties");
		ImGui::Separator();
		snprintf(m_buffer, sizeof(m_buffer), "%s", m_level.m_name.c_str());
		if (ImGui::InputText("Name", m_buffer, IM_ARRAYSIZE(m_buffer))) {
			m_level.m_name = std::string(m_buffer);
			m_parent.setNeedToSave(true);
		}
		glm::ivec2 dims(m_level.m_tileGrid.getWidth(), m_level.m_tileGrid.getHeight());
		if (ImGui::DragInt2("[W, H]", &dims.x, 1.0f, 10, 500)) {
			m_level.m_tileGrid.resize(dims.x, dims.y);
			m_parent.setNeedToSave(true);
		}
		if (ImGui::Checkbox("Dynamic time", &m_level.m_weather.m_dynamic)) {
			m_parent.setNeedToSave(true);
		}
		if (m_level.m_weather.m_dynamic) {
			if (ImGui::SliderFloat("Day time", &m_level.m_weather.m_time, 0, 24, "%.f")) {
				m_parent.setNeedToSave(true);
			}
		}
		else {
			if (ImGui::ColorEdit3("Ambient", &m_level.m_weather.m_ambient.x)) {
				m_parent.setNeedToSave(true);
			}
		}
	}
	ImGui::EndChild();
	if (m_selectedObject != nullptr && !m_parent.isActiveTool(ToolType::PLACE)) {
		/* Creation Selected Object properties Group */
		if (ImGui::BeginChild("Object properties", ImVec2(-1.0f, 200.0f), ImGuiChildFlags_Borders)) {
			std::string title = "Object properties: " + PathHelper::getFileName(m_selectedObject->getPath());
			ImGui::Text(title.c_str());
			ImGui::Separator();
			if (isSelectedTypeOf<Tile>()) {
				Tile* tile = static_cast<Tile*>(m_selectedObject);
				glm::ivec4 rect = {tile->getPosX(), tile->getPosY(), tile->getTexWidth(), tile->getTexHeight()};
				int width = m_level.m_tileGrid.getWidth();
				int height = m_level.m_tileGrid.getHeight();
				if (ImGui::SliderInt4("[X, Y, W, H]", &rect.x, 0, std::max(width, height))) {
					m_level.m_tileGrid.setTileTransform(tile, rect.x, rect.y, rect.z, rect.w);
					m_parent.setNeedToSave(true);
				}
			}
			else if (isSelectedTypeOf<Emitter>()) {
				Emitter* emitter = static_cast<Emitter*>(m_selectedObject);
				if (ImGui::DragFloat2("[X, Y]", &emitter->pos.x, 1.0f, 0.0f, 0.0f, "%.f")) {
					m_parent.setNeedToSave(true);
				}
				if (ImGui::DragFloat2("Size range", &emitter->sizeRange.x, 1.0f, 0.0f, 0.0f, "%.f")) {
					m_parent.setNeedToSave(true);
				}
			}
			else if (m_selectedObject->getIBody() != nullptr) {
				ITransform* obj = m_selectedObject->getIBody();
				float angle = RadToDeg(obj->getAngle());
				glm::vec2 pos = obj->getPos();
				glm::vec2 scale = obj->getScale();
				if (ImGui::SliderFloat("Angle", &angle, 0, 360, "%.f")) {
					obj->setAngle(DegToRad(angle));
					m_parent.setNeedToSave(true);
				}
				if (ImGui::DragFloat2("Position", &pos.x, 1.0f, 0.0f, 0.0f, "%.f")) {
					obj->setPos(pos);
					m_parent.setNeedToSave(true);
				}
				if (ImGui::DragFloat2("Scale", &scale.x, 0.1f, 0.1f, 10.0f, "%.1f")) {
					obj->setScale(scale);
					m_parent.setNeedToSave(true);
				}
			}
		}
		ImGui::EndChild();
	}
	
}

std::string LevelEditor::getName() const
{
	return "Level Editor";
}

bool LevelEditor::load(const std::string& path)
{
	return m_parent.getObjectManager().loadDirect(path, m_level);
}

bool LevelEditor::save()
{
	return m_parent.getObjectManager().saveDirect(m_level.getPath(), m_level);
}

void LevelEditor::draw(TileRenderer& tileRenderer, const glm::vec4& box)
{
	tileRenderer.render(m_level, box);
}

void LevelEditor::draw(LightRenderer& lightRenderer, const glm::vec4& box)
{
	if (m_selectedObject != nullptr && m_parent.isActiveTool(ToolType::PLACE) &&
		m_parent.isMouseOnGame() && isSelectedTypeOf<Light>()) {
		lightRenderer.draw(*m_selectedObject);
	}
	lightRenderer.render(m_level, box);
}

void LevelEditor::draw(EntityRenderer& entityRenderer, const glm::vec4& box)
{
	if (m_selectedObject != nullptr && m_parent.isActiveTool(ToolType::PLACE) &&
		m_parent.isMouseOnGame() && !isSelectedTypeOf<Light>()) {
		entityRenderer.draw(*m_selectedObject);
	}
	entityRenderer.render(m_level, box);
}

void LevelEditor::drawDebug(TileRenderer& tileRenderer, const glm::vec4& box)
{
	if (m_parent.debug(DebugType::TILES) && !m_parent.debug(DebugType::SELECTED)) {
		tileRenderer.renderDebug(m_level, box);
	}
}

void LevelEditor::drawDebug(LightRenderer& lightRenderer, const glm::vec4& box)
{
	if (m_parent.debug(DebugType::LIGHTS) && !m_parent.debug(DebugType::SELECTED)) {
		lightRenderer.renderDebug(m_level, box);
	}
}

void LevelEditor::drawDebug(EntityRenderer& entityRenderer, const glm::vec4& box)
{
	if (m_parent.debug(DebugType::ENTITIES) && !m_parent.debug(DebugType::SELECTED)) {
		entityRenderer.renderDebug(m_level, box);
	}
	if (m_selectedObject != nullptr && m_parent.isActiveTool(ToolType::PLACE)) {
		if (m_parent.isMouseOnGame()) {
			m_selectedObject->drawDebug(entityRenderer.getDebugRenderer(), m_selectedColor);
		}
	}
	else if (m_selectedObject != nullptr) {
		m_selectedObject->drawDebug(entityRenderer.getDebugRenderer(), m_selectedColor);
	}
}

void LevelEditor::simulate(float deltaTime)
{
	m_level.update(deltaTime);
}

void LevelEditor::startSimulation()
{
	for (auto& e : m_level.m_emitters) {
		if (e->light) {
			m_level.m_emitterParticleLight.add(*e);
		}
		else {
			m_level.m_emitterParticle.add(*e);
		}
	}
}

void LevelEditor::stopSimulation()
{
	m_level.m_emitterParticleLight.removeAll();
	m_level.m_emitterParticle.removeAll();
}

void LevelEditor::toolChanged()
{
	if (m_parent.isActiveTool(ToolType::PLACE) && m_selectedTypeIndex >= 0 && m_selectedObjectIndex >= 0) {
		m_selectedObject = m_parent.loadObject(m_selectedTypeIndex, m_selectedObjectIndex);
	}
	else {
		m_selectedObject = nullptr;
	}
}

void LevelEditor::getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle)
{
	name = m_level.m_name;
	size = glm::vec2(m_level.m_tileGrid.getWidth(), m_level.m_tileGrid.getHeight());
}

void LevelEditor::select(glm::vec2 point)
{
	if (m_parent.isActiveTool(ToolType::PLACE)) {
		if (m_selectedObject == nullptr) return;

		if (isSelectedTypeOf<Tile>()) {
			Tile* tile = static_cast<Tile*>(m_selectedObject);
			tile->setPosX((int)(point.x / TILESIZE));
			tile->setPosY((int)(point.y / TILESIZE));
			m_level.m_tileGrid.copyTile(tile);
			m_parent.setNeedToSave(true);
		}
		else if (isSelectedTypeOf<Emitter>()) {
			Emitter* emitter = static_cast<Emitter*>(m_selectedObject);
			emitter->pos = point;
			m_level.createComponent<Emitter>(emitter);
			m_parent.setNeedToSave(true);
		}
		else if (m_selectedObject->getIBody() != nullptr) {
			ITransform* obj = m_selectedObject->getIBody();
			obj->setPos(point - obj->getHalfDims());
			if (isSelectedTypeOf<Light>()) {
				m_level.createComponent<Light>(static_cast<Light*>(m_selectedObject));
			} else if (isSelectedTypeOf<Sprite>()) {
				m_level.createComponent<Sprite>(static_cast<Sprite*>(m_selectedObject));
			}
			m_parent.setNeedToSave(true);
		}
	}
	else {
		int depth = 0;
		auto oldSelectedObject = m_selectedObject;
		m_selectedObject = nullptr;

		if (m_selectedObject == nullptr) {
			for (auto& emitter : m_level.m_emitters) {
				if (MathUtils::isPointInsideCircle(point, emitter->pos, EMITTER_RADIUS)) {
					m_selectedObject = emitter.get();
					break;
				}
			}
		}
		if (m_selectedObject == nullptr) {
			for (auto& light : m_level.m_lights) {
				if (MathUtils::isPointInsideShape(point, light->getShape()) &&
					light->getSheet().depth >= depth) {
					depth = light->getSheet().depth;
					m_selectedObject = light.get();
				}
			}
		}
		if (m_selectedObject == nullptr) {
			for (auto& sprite : m_level.m_sprites) {
				if (MathUtils::isPointInsideShape(point, sprite->getShape()) &&
					sprite->getSheet().depth >= depth) {
					depth = sprite->getSheet().depth;
					m_selectedObject = sprite.get();
				}
			}
		}
		if (m_selectedObject == nullptr) {
			m_selectedObject = m_level.m_tileGrid.getTile(point);
		}
		if (m_selectedObject == nullptr) {
			m_selectedObject = oldSelectedObject;
		}
	}
}

void LevelEditor::move(glm::vec2 point)
{
	if (m_selectedObject == nullptr) return;

	if (m_parent.isActiveTool(ToolType::PLACE)) {
		if (isSelectedTypeOf<Tile>()) {
			Tile* tile = static_cast<Tile*>(m_selectedObject);
			tile->m_destRect.x = point.x - (TILESIZE / 2.0f);
			tile->m_destRect.y = point.y - (TILESIZE / 2.0f);
			m_parent.setDebug(DebugType::TILES);
		}
		else if (isSelectedTypeOf<Emitter>()) {
			Emitter* emitter = static_cast<Emitter*>(m_selectedObject);
			emitter->pos = point;
		}
		else if (m_selectedObject->getIBody() != nullptr) {
			ITransform* obj = m_selectedObject->getIBody();
			obj->setPos(point - obj->getHalfDims());
		}
	}
}

void LevelEditor::drag(glm::vec2 delta, glm::vec2 point)
{
	if (m_selectedObject == nullptr) return;

	if (m_parent.isActiveTool(ToolType::RESIZE)) {
		if (isSelectedTypeOf<Tile>()) {
			Tile* tile = static_cast<Tile*>(m_selectedObject);
			m_level.m_tileGrid.expandTile(tile, point);
			m_parent.setNeedToSave(true);
		}
		else if (m_selectedObject->getIBody() != nullptr) {
			ITransform* obj = m_selectedObject->getIBody();
			obj->incrScale(delta * 0.01f);
			m_parent.setNeedToSave(true);
		}
	}
	else if (m_parent.isActiveTool(ToolType::ROTATE)) {
		float angle = DegToRad((std::abs(delta.x) > std::abs(delta.y)) ? delta.x : delta.y);
		if (m_selectedObject->getIBody() != nullptr) {
			ITransform* obj = m_selectedObject->getIBody();
			obj->rotate(angle);
			m_parent.setNeedToSave(true);
		}
	}
	else if (m_parent.isActiveTool(ToolType::MOVE)) {
		if (isSelectedTypeOf<Emitter>()) {
			Emitter* emitter = static_cast<Emitter*>(m_selectedObject);
			emitter->pos = point;
		}
		else if (m_selectedObject->getIBody() != nullptr) {
			ITransform* obj = m_selectedObject->getIBody();
			obj->incrPos(delta);
			m_parent.setNeedToSave(true);
		}
	}
}

void LevelEditor::dragOver(glm::vec2 point)
{}

void LevelEditor::action(glm::vec2 point)
{
	if (m_selectedObject == nullptr) return;

	if (m_parent.isActiveTool(ToolType::DELETE)) {
		if (isSelectedTypeOf<Tile>()) {
			Tile* tile = static_cast<Tile*>(m_selectedObject);
			m_level.m_tileGrid.deleteTile(tile);
			m_selectedObject = nullptr;
			m_parent.setNeedToSave(true);
		}
		else {
			if (isSelectedTypeOf<Light>()) {
				m_level.destroyComponent<Light>(m_selectedObject->getIndex());
			} else if (isSelectedTypeOf<Sprite>()) {
				m_level.destroyComponent<Sprite>(m_selectedObject->getIndex());
			} else if (isSelectedTypeOf<Emitter>()) {
				m_level.destroyComponent<Emitter>(m_selectedObject->getIndex());
			}
			m_selectedObject = nullptr;
			m_parent.setNeedToSave(true);
		}
	}
}

