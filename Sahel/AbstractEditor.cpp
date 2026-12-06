#include "AbstractEditor.h"
#include "IComponent.h"
#include "ObjectManager.h"
#include "TileRenderer.h"
#include "LightRenderer.h"
#include "EntityRenderer.h"
#include "EditorGui.h"
#include "Shape2D.h"
#include <TileSheet.h>

AbstractEditor::AbstractEditor(EditorGui& parent, IComponent& fileManager) : 
	m_parent(parent), m_component(fileManager)
{}

AbstractEditor::~AbstractEditor()
{}

bool AbstractEditor::remove()
{
	return m_parent.getObjectManager().remove(m_component.getPath());
}

bool AbstractEditor::rename(const std::string& newPath)
{
	const std::string oldPath = m_component.getPath();
	m_component.setPath(newPath);
	bool saved = save();
	if (saved) {
		m_parent.getObjectManager().remove(oldPath);
	}
	else {
		m_component.setPath(oldPath);
	}
	return saved;
}

bool AbstractEditor::copy(const std::string& newPath)
{
	const std::string oldPath = m_component.getPath();
	m_component.setPath(newPath);
	bool saved = save();
	m_component.setPath(oldPath);
	return saved;
}

void AbstractEditor::draw(TileRenderer& tileRenderer, const glm::vec4& box) {}
void AbstractEditor::draw(LightRenderer & lightRenderer, const glm::vec4& box) {}
void AbstractEditor::draw(EntityRenderer & entityRenderer, const glm::vec4& box) {}

void AbstractEditor::drawDebug(TileRenderer& tileRenderer, const glm::vec4& box) {}
void AbstractEditor::drawDebug(LightRenderer& lightRenderer, const glm::vec4& box) {}
void AbstractEditor::drawDebug(EntityRenderer& entityRenderer, const glm::vec4& box) {}

void AbstractEditor::drawShape(Shape2D& shape, const char* label)
{
	if (ImGui::BeginChild(label, ImVec2(0.0f, 80.0f), ImGuiChildFlags_Borders)) {
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetStyle().FramePadding.x);
		ImGui::Text(label);
		ImGui::Separator();
		glm::vec2 pos = shape.getPos();
		glm::vec2 dims = shape.getDims();
		if (ImGui::DragFloat2("[X, Y]", &pos.x, 1.0f, 0.0f, 0.0f, "%.f")) {
			shape.setPos(pos);
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat2("[W, H]", &dims.x, 1.0f, 0.0f, 0.0f, "%.f")) {
			shape.setWidth(dims.x);
			shape.setHeight(dims.y);
			m_parent.setNeedToSave(true);
		}
	}
	ImGui::EndChild();
}

bool AbstractEditor::drawSprite(NS2::TileSheet& sprite, const char* label) {
	bool flag = false; // true only when texture is updated!

	if (ImGui::BeginChild(label, ImVec2(0.0f, 170.0f), ImGuiChildFlags_Borders)) {
		ImGui::SetCursorPosX(ImGui::GetCursorPosX() + ImGui::GetStyle().FramePadding.x);
		ImGui::Text(label);
		ImGui::Separator();
		const ImVec2 widgetDims = ImVec2(120.0f, 0.0f);
		if (ImGui::Selectable("Inverse X axis", sprite.getInvX(), 0, widgetDims)) {
			sprite.inverseX(!sprite.getInvX());
			m_parent.setNeedToSave(true);
		}
		ImGui::SameLine();
		if (ImGui::Selectable("Inverse Y axis", sprite.getInvY(), 0, widgetDims)) {
			sprite.inverseY(!sprite.getInvY());
			m_parent.setNeedToSave(true);
		}
		ImGui::PushItemWidth(80.0f);
		glm::ivec2 uv{ sprite.getUvRect().z, sprite.getUvRect().w };
		if (ImGui::DragInt2("UV [W, H]", &uv.x, 1, 1, 10)) {
			sprite.setUvRect(static_cast<float>(uv.x), static_cast<float>(uv.y));
			m_parent.setNeedToSave(true);
		}
		ImGui::PopItemWidth();
		ImGui::PushItemWidth(80.0f);
		glm::ivec2 dims{ sprite.getDimsX(), sprite.getDimsY() };
		if (ImGui::DragInt2("##Multi [W, H]", &dims.x, 1, 1, 10)) {
			sprite.setDims(dims.x, dims.y);
			m_parent.setNeedToSave(true);
		}
		ImGui::PopItemWidth();
		ImGui::PushItemWidth(40.0f);
		ImGui::SameLine();
		int index = sprite.getIndex();
		if (ImGui::SliderInt("Multi [W, H] [Index]", &index, 0, sprite.getDim() - 1)) {
			sprite.setIndex(index);
			m_parent.setNeedToSave(true);
		}
		ImGui::PopItemWidth();
		m_parent.drawColor(sprite.color);
		m_parent.drawEnum(sprite.depth, TypeHelper::depthTypes, "Depth");
		flag = m_parent.drawTexture(sprite.texture);
	}
	ImGui::EndChild();
	return flag;
}