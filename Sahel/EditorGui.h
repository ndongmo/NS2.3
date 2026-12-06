/**
 * @file EditorGui.h
 * @brief Editor GUI overlay layout for the game application.
 */

#pragma once

#include <IGuiWindow.h>
#include <IOManager.h>
#include <imgui/imgui.h>
#include <CoreTypes.h>
#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

class EditorScreen;
class AbstractEditor;
class ObjectManager;
class TileRenderer;
class LightRenderer;
class EntityRenderer;
class Level;
class LevelEditor;
class IComponent;

namespace NS2 {
	class ResourceManager;
}

enum class ModalType {
	CREATE, COPY, DELETE, RENAME, CHANGE_TYPE, CHANGE_OBJECT, ERROR, EXIT, NONE
};
enum ToolType : int {
	SELECT	= 0,
	MOVE	= 1,
	RESIZE	= 2,
	ROTATE	= 3,
	PLACE	= 4,
	ATTACH	= 5,
	COPY	= 6,
	DELETE  = 7
};
enum DebugType : int {
	DEBUG		= 1 << 0,  // 0x001
	SELECTED	= 1 << 1,  // 0x002
	BODY		= 1 << 2,  // 0x004
	DRAW_PART	= 1 << 3,  // 0x008
	COLL_PART	= 1 << 4,  // 0x010
	TREE		= 1 << 5,  // 0x020
	NODE		= 1 << 6,  // 0x040
	EDGE		= 1 << 7,  // 0x080
	TILES		= 1 << 8,  // 0x100
	LIGHTS		= 1 << 9,  // 0x200
	SENSORS		= 1 << 10, // 0x400
	ENTITIES	= 1 << 11, // 0x800
};

constexpr const char* STR_NONE = "NONE";

class EditorGui : public NS2::IGuiWindow
{
public:
	EditorGui(EditorScreen& parent);
	~EditorGui();

	void update(float deltaTime);

	void clear();
	void onExit();

	void draw(LightRenderer& lightRenderer, const glm::vec4& box);
	void draw(TileRenderer& tileRenderer, const glm::vec4& box);
	void draw(EntityRenderer& entityRenderer, const glm::vec4& box);
	void drawDebug(TileRenderer& tileRenderer, const glm::vec4& box);
	void drawDebug(LightRenderer& lightRenderer, const glm::vec4& box);
	void drawDebug(EntityRenderer& entityRenderer, const glm::vec4& box);

	void initGui() override;
	void onDraw() override;

	void setNeedToSave(bool needSave) { m_needSave = needSave; }
	void setDebug(int typeMask, bool enable = true);
	void setCameraPos(glm::vec2 pos);
	void setCameraScale(float scale);
	void startSimulation();
	void stopSimulation();

	NS2::ResourceManager& getResourceManager() const;
	ObjectManager& getObjectManager() const;
	glm::vec3 getAmbient();
	glm::vec2 getScreenSize() const;
	glm::vec2 getScreenCenter() const;
	AbstractEditor* getCurrentEditor();
	AbstractEditor* getEditor(int type);
	IComponent* loadObject(int type, int index);
	bool isCtrlPressed() const { return m_ctrlPressed; }
	bool isSelectedEditor(int type);
	bool isMouseOnGame() { return m_mouseOnGame; }
	bool debug(int typeMask) const { return m_debugMask & typeMask; }
	bool isActiveTool(int tool) const { return m_activeTool == tool; }
	bool onSimulation() { return m_simulationOn; }
	std::string getNamePrefix(int typeIndex, int objectIndex) const;
	unsigned int getModalIndex(int typeIndex, const std::string& name) const;
	const std::vector<std::string>& getObjects(int typeIndex);
	const std::vector<NS2::DirEntry>& getAssets() const { return m_assets; }
	const std::vector<std::pair<unsigned char, std::string>>& getTypes() const { return m_objectTypes; }

private:
	void drawToolBar();
	void drawLeftSidebar();
	void drawRightSidebar();
	void drawModals();
	void changeType(int index);
	void changeObject(int index);
	void loadObjectTypes(int typeIndex);
	void handleInputEvent();
	glm::vec2 getWorldCoord(ImVec2 coords);

	bool m_ctrlPressed = false;
	bool m_mouseOnGame = false;
	bool m_isDragging = false;
	bool m_needSave = false;
	bool m_simulationOn = false;
	int m_selectedTypeIndex = -1;
	int m_selectedObjectIndex = -1;
	int m_pendingTypeIndex = -1;
	int m_pendingObjectIndex = -1;
	unsigned char m_modalIndex = 0;
	float m_simulationFactor = 1.0f;
	glm::vec2 m_lastDragWorldPos{ 0.0f };

	std::vector<NS2::DirEntry> m_assets;
	std::vector<std::vector<std::string>> m_objects;
	std::vector<std::unique_ptr<AbstractEditor>> m_editors;
	std::vector<std::pair<unsigned char, std::string>> m_objectTypes;

	// --- Interactive Modal Dialogue Assets ---
	char m_buffer[256] = "";  // Text storage for input prompts
	ModalType m_activeModal = ModalType::NONE;
	ModalType m_previousModal = ModalType::NONE;
	int m_activeTool = ToolType::SELECT;
	int m_debugMask = 0;

public:
	bool drawColor(NS2::ColorRGBA8& color, const char* label = "Color");
	bool drawTexture(NS2::GLTexture*& texture, const char* label = "Texture");
	bool drawCombo(unsigned char& currentValue, const std::unordered_map<unsigned char, std::string>& enumMap, const char* label);
	void drawCheckbox(const char* name, int& mask, int flag);
	bool drawGameType(int selected, int& key);
	bool drawObjects(int selectedType, int selectedObject, int& key);

	template <typename T, typename Container>
	bool drawEnum(T& currentValue, const Container& enumMap, const char* label) {
		bool result = false;
		std::string previewText = enumMap.at(currentValue);
		if (ImGui::BeginCombo(label, previewText.c_str())) {
			for (const auto& [typeKey, typeName] : enumMap) {
				T enumKey = static_cast<T>(typeKey);
				bool isSelected = (currentValue == enumKey);

				if (ImGui::Selectable(typeName.c_str(), isSelected) && !isSelected) {
					currentValue = enumKey;
					m_needSave = true;
					result = true;
				}
				if (isSelected) {
					ImGui::SetItemDefaultFocus();
				}
			}
			ImGui::EndCombo();
		}
		return result;
	}
};
