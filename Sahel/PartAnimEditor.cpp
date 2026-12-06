#include "PartAnimEditor.h"
#include "EditorGui.h"
#include "PathHelper.h"
#include "ObjectManager.h"
#include "TileRenderer.h"
#include "EntityRenderer.h"
#include <Logger.h>

PartAnimEditor::PartAnimEditor(EditorGui& parent) : AbstractEditor(parent, m_clip)
{
	m_animator.setClip(&m_clip);
}

bool PartAnimEditor::create(const std::string& path, unsigned int type)
{
	m_clip.m_bodyType = static_cast<BodyType>(type);
	m_clip.m_path = path;

	return true;
}

void PartAnimEditor::update()
{
	const auto& bodyList = m_parent.getObjects(GameType::TYPE_BODY);
	const std::string& bodyPrefix = m_parent.getNamePrefix(GameType::TYPE_BODY, m_clip.m_bodyType);
	for (const auto& bodyPath : bodyList) {
		if (PathHelper::getFileName(bodyPath).starts_with(bodyPrefix)) {
			m_parent.getObjectManager().loadUnique(bodyPath, m_body);
			break;
		}
	}
	if (!m_body.getPath().empty()) {
		m_body.setCenter(m_parent.getScreenCenter());
	}
	else {
		logE << "There is no instance of the body '" << bodyPrefix << "' created!" << std::endl <<
			"You must firt create at least one instance of the body before creating the part animation!"
			<< std::endl;
	}
	m_animator.setClip(&m_clip);
	m_selectedJointIndex = -1;
	m_selectedPartIndex = -1;
	m_selectedStepIndex = -1;
	m_selectedTrackIndex = -1;
	m_parent.setDebug(DebugType::SELECTED);
}

void PartAnimEditor::onDraw()
{
	/* Creation Body Group */
	if (ImGui::BeginChild("Body", ImVec2(0.0f, 40.0f), ImGuiChildFlags_Borders)) {
		const auto& bodyList = m_parent.getObjects(GameType::TYPE_BODY);
		std::string previewText = "- Select Body -";
		if (!m_body.getPath().empty()) {
			previewText = PathHelper::getFileName(m_body.getPath());
		}
		if (ImGui::BeginCombo("Body", previewText.c_str())) {
			for (int i = 0; i < (int)bodyList.size(); i++) {
				std::string listLabel = PathHelper::getFileName(bodyList[i]);
				if (listLabel.starts_with(m_parent.getNamePrefix(GameType::TYPE_BODY, m_clip.m_bodyType))) {
					bool isSelected = (bodyList[i] == m_body.getPath());
					if (ImGui::Selectable(listLabel.c_str(), isSelected) && !isSelected) {
						m_parent.getObjectManager().loadUnique(bodyList[i], m_body);
						m_body.setCenter(m_parent.getScreenCenter());
						if (m_selectedStepIndex >= 0) {
							m_animator.setClip(&m_clip);
							m_animator.apply(m_body, m_selectedStepIndex);
						}
					}
				}
			}
			ImGui::EndCombo();
		}
	}
	ImGui::EndChild();
	/* Creation Properties Group */
	if (ImGui::BeginChild("Properties", ImVec2(0.0f, 110.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Properties");
		ImGui::Separator();
		if (ImGui::BeginTable("PropertiesTable", 2)) {
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			if (ImGui::SliderInt("Repeat", &m_clip.m_repeat, -1, 100)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::TableSetColumnIndex(1);
			ImGui::PushItemWidth(70.0f);
			if (ImGui::DragFloat("Back Duration", &m_clip.m_backDuration, 1.0f, 0.0f, 0.0f, "%.1f")) {
				m_parent.setNeedToSave(true);
			}
			ImGui::PopItemWidth();
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			if (ImGui::Checkbox("Roll back animation", &m_clip.m_back)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::TableSetColumnIndex(1);
			if (ImGui::Checkbox("Alternate moves", &m_clip.m_alternate)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::TableNextRow();
			ImGui::TableSetColumnIndex(0);
			if (ImGui::Checkbox("Right Anim", &m_clip.m_rightAnim)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::TableSetColumnIndex(1);
			if (ImGui::Checkbox("Blocking", &m_clip.m_blocking)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::EndTable();
		}
	}
	ImGui::EndChild();
	const float frameHeight = ImGui::GetFrameHeight();
	const float buttonWidth = frameHeight; // Makes the "-" button a clean square
	const float spacing = ImGui::GetStyle().ItemSpacing.x;
	/* Creation Moves Group */
	if (ImGui::BeginChild("Steps", ImVec2(140.0f, 160.0f), ImGuiChildFlags_Borders)) {
		if (ImGui::BeginChild("Left steps panel", ImVec2(0.0f, 120.0f), ImGuiChildFlags_Borders)) {
			for (unsigned int i = 0; i < m_clip.m_moves.size(); ++i) {
				StepData& step = m_clip.m_moves[i];
				ImGui::PushID(static_cast<int>(i));
				std::string label = "Move #" + std::to_string(i);
				bool isSelected = (m_selectedStepIndex == i);
				float selectableWidth = ImGui::GetContentRegionAvail().x - buttonWidth - spacing;
				if (ImGui::Selectable(label.c_str(), isSelected, 0, ImVec2(selectableWidth, frameHeight)) && !isSelected) {
					setSelectedStep(i);
				}
				ImGui::SameLine();
				if (ImGui::Button("-", ImVec2(buttonWidth, frameHeight))) {
					setSelectedStep(i - 1);
					m_animator.removeStep(m_clip, &m_body, i);
					m_parent.setNeedToSave(true);
					--i; // Adjust index since we shunted elements backwards
				}
				ImGui::PopID();
			}
		}
		ImGui::EndChild();
		if (ImGui::Button("Add Move", ImVec2(-1, 0))) {
			m_animator.addStep(m_clip);
			setSelectedStep(static_cast<int>(m_clip.m_moves.size()) - 1);
			m_parent.setNeedToSave(true);
		}
	}
	ImGui::EndChild();
	if (m_selectedStepIndex >= 0 && m_selectedStepIndex < (int)m_clip.m_moves.size()) {
		StepData& step = m_clip.m_moves[m_selectedStepIndex];
		ImGui::SameLine();
		/* Creation Tracks Group */
		if (ImGui::BeginChild("Tracks", ImVec2(00.0f, 160.0f), ImGuiChildFlags_Borders)) {
			if (ImGui::BeginChild("Right Tracks Panel", ImVec2(0.0f, 120.0f), ImGuiChildFlags_Borders)) {
				for (unsigned int i = 0; i < step.tracks.size(); ++i) {
					TrackData& track = step.tracks[i];
					ImGui::PushID(static_cast<int>(i));
					std::string label = TypeHelper::getBodyJointName(m_clip.m_bodyType, track.id);
					bool isSelected = (m_selectedTrackIndex == i);
					float selectableWidth = ImGui::GetContentRegionAvail().x - buttonWidth - spacing;
					if (ImGui::Selectable(label.c_str(), isSelected, 0, ImVec2(selectableWidth, frameHeight)) && !isSelected) {
						setSelectedTrack(i);
					}
					ImGui::SameLine();
					if (ImGui::Button("-", ImVec2(buttonWidth, frameHeight))) {
						setSelectedTrack(i - 1);
						m_animator.removeTrack(m_clip, &m_body, m_selectedStepIndex, track.id);
						m_parent.setNeedToSave(true);
						--i; // Adjust index since we shunted elements backwards
					}
					ImGui::PopID();
				}
			}
			ImGui::EndChild();
			std::string previewText = "-Select Joint-";
			const auto& jointList = TypeHelper::bodyJoints[m_clip.m_bodyType];
			if (m_selectedJointIndex >= 0) {
				previewText = jointList[m_selectedJointIndex].name;
			}
			if (ImGui::BeginCombo("##Joints", previewText.c_str())) {
				for (unsigned int i = 0; i < jointList.size(); ++i) {
					const BodyJoint& joint = jointList[i];
					bool isSelected = (m_selectedJointIndex == joint.jointIndex);
					if (ImGui::Selectable(joint.name.c_str(), isSelected) && !isSelected) {
						m_selectedJointIndex = joint.jointIndex;
					}
				}
				ImGui::EndCombo();
			}
			if (m_selectedJointIndex >= 0) {
				ImGui::SameLine();
				if (ImGui::Button("Add", ImVec2(0.0f, frameHeight))) {
					m_animator.addTrack(m_clip, m_selectedStepIndex, m_selectedJointIndex);
					setSelectedTrack(static_cast<int>(step.tracks.size()) - 1);
					step.tracks.back().duration = step.duration;
					step.tracks.back().backDuration = step.backDuration;
					m_parent.setNeedToSave(true);
				}
			}
		}
		ImGui::EndChild();
		if (ImGui::BeginChild("Move", ImVec2(-1.0f, 80.0f), ImGuiChildFlags_Borders)) {
			ImGui::Text("Properties: Move #%d", m_selectedStepIndex);
			ImGui::Separator();
			ImGui::PushItemWidth(120.0f);
			if (ImGui::SliderInt("Repeat", &step.repeat, -1, 100)) {
				m_parent.setNeedToSave(true);
			}
			ImGui::SameLine(0.0f, 40.0f);
			if (ImGui::Checkbox("Back", &step.back)) {
				m_parent.setNeedToSave(true);
			}
			if (ImGui::DragFloat("Dur.", &step.duration, 1.0f, 0.0f, 0.0f, "%.f")) {
				step.setDuration(step.duration);
				m_parent.setNeedToSave(true);
			}
			ImGui::SameLine();
			if (ImGui::DragFloat("Back Dur.", &step.backDuration, 1.0f, 0.0f, 0.0f, "%.f")) {
				step.setBackDuration(step.backDuration);
				m_parent.setNeedToSave(true);
			}
			ImGui::PopItemWidth();
		}
		ImGui::EndChild();
		if (m_selectedTrackIndex >= 0 && m_selectedTrackIndex < (int)step.tracks.size()) {
			TrackData& track = step.tracks[m_selectedTrackIndex];
			if (ImGui::BeginChild("Joint", ImVec2(-1.0f, 0.0f), ImGuiChildFlags_Borders)) {
				ImGui::Text("Properties: %s", TypeHelper::getBodyJointName(m_clip.m_bodyType, track.id).c_str());
				ImGui::Separator();
				float angle = RadToDeg(track.target.angle);
				Joint2D joint = m_body.getJoint(track.id);
				if (ImGui::SliderFloat("Angle", &angle, RadToDeg(joint.lower.a), RadToDeg(joint.upper.a), "%.f")) {
					track.target.angle = DegToRad(angle);
					if (track.target.scale.x != track.target.scale.y) {
						track.target.scale.y = track.target.scale.x;
					}
					m_animator.applyJoint(m_body, m_selectedStepIndex, joint.index);
					m_parent.setNeedToSave(true);
				}
				ImGui::PushItemWidth(100.0f);
				if (ImGui::SliderFloat("##X", &track.target.pos.x, joint.lower.pos.x, joint.upper.pos.x, "%.f")) {
					m_animator.applyJoint(m_body, m_selectedStepIndex, joint.index);
					m_parent.setNeedToSave(true);
				}
				ImGui::SameLine();
				if (ImGui::SliderFloat("Position", &track.target.pos.y, joint.lower.pos.y, joint.upper.pos.y, "%.f")) {
					m_animator.applyJoint(m_body, m_selectedStepIndex, joint.index);
					m_parent.setNeedToSave(true);
				}
				ImGui::PopItemWidth();
				if (ImGui::DragFloat2("Scale", &track.target.scale.x, 0.1f, -10.0f, 10.0f, "%.1f")) {
					if (track.target.angle != 0.0f &&  track.target.scale.x != track.target.scale.y) {
						track.target.scale.y = track.target.scale.x;
					}
					m_animator.applyJoint(m_body, m_selectedStepIndex, joint.index);
					m_parent.setNeedToSave(true);
				}
				auto& sprite = m_body.getPart(joint.child).getSprite();
				NS2::ColorRGBA8 color = sprite.color;
				if (m_parent.drawColor(color)) {
					track.target.color.r += (float)(color.r - sprite.color.r);
					track.target.color.g += (float)(color.g - sprite.color.g);
					track.target.color.b += (float)(color.b - sprite.color.b);
					track.target.color.a += (float)(color.a - sprite.color.a);
					m_animator.applyJoint(m_body, m_selectedStepIndex, joint.index);
					m_parent.setNeedToSave(true);
				}
				ImGui::PushItemWidth(80.0f);
				if (ImGui::DragFloat("##Start Time", &track.startTime, 1.0f, 0.0f, 0.0f, "%.f")) {
					step.recalcDurations();
					m_parent.setNeedToSave(true);
				}
				ImGui::SameLine();
				if (ImGui::DragFloat("[Start, Duration]", &track.duration, 1.0f, 0.0f, 0.0f, "%.f")) {
					step.recalcDurations();
					m_parent.setNeedToSave(true);
				}
				if (ImGui::DragFloat("##Start Time Back", &track.startBackTime, 1.0f, 0.0f, 0.0f, "%.f")) {
					step.recalcDurations();
					m_parent.setNeedToSave(true);
				}
				ImGui::SameLine();
				if (ImGui::DragFloat("[Start, Duration] Back", &track.backDuration, 1.0f, 0.0f, 0.0f, "%.f")) {
					step.recalcDurations();
					m_parent.setNeedToSave(true);
				}
				ImGui::PopItemWidth();
			}
			ImGui::EndChild();
		}
	}
}

std::string PartAnimEditor::getName() const
{
	return "Part Anim Editor";
}

bool PartAnimEditor::load(const std::string& path)
{
	return m_parent.getObjectManager().loadUnique(path, m_clip);
}

bool PartAnimEditor::save()
{
	return m_parent.getObjectManager().save(m_clip.getPath(), m_clip);
}

void PartAnimEditor::draw(EntityRenderer& renderer, const glm::vec4& box)
{
	renderer.draw(m_body);
}

void PartAnimEditor::drawDebug(TileRenderer& renderer, const glm::vec4& box)
{
	if (m_parent.debug(DebugType::DRAW_PART)) {
		for (const auto& part : m_body.getParts()) {
			renderer.drawDebug(part.getDrawShape());
		}
	}
}

void PartAnimEditor::drawDebug(EntityRenderer& renderer, const glm::vec4& box)
{
	if (m_parent.debug(DebugType::BODY)) {
		m_body.drawDebug(renderer.getDebugRenderer(), renderer.getDebugColor());
	}
	if (m_parent.debug(DebugType::COLL_PART)) {
		for (auto& j : m_body.getJoints()) {
			renderer.getDebugRenderer().drawCircle(j.point, renderer.getDebugColor(), 2.0f);
		}
	}
	if (m_parent.debug(DebugType::SELECTED) && m_selectedPartIndex >= 0) {
		Part& part = m_body.getPart(m_selectedPartIndex);
		part.getShape().drawDebug(renderer.getDebugRenderer(), m_selectedColor);
		if (part.getParentJoint() >= 0) {
			renderer.getDebugRenderer().drawCircle(m_body.getJoint(part.getParentJoint()).point, m_selectedColor, 2.0f);
		}
	}
}

void PartAnimEditor::simulate(float deltaTime)
{
	m_animator.update(m_body, deltaTime);
	if (!m_animator.isRunning()) {
		m_parent.stopSimulation();
	}
}

void PartAnimEditor::startSimulation()
{
	m_animator.resetBody(m_body);
	m_animator.start();
}

void PartAnimEditor::stopSimulation()
{
	m_animator.resetBody(m_body);
	if (m_selectedStepIndex >= 0) {
		m_animator.apply(m_body, (uint16_t)m_selectedStepIndex);
	}
}

void PartAnimEditor::getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle)
{
	name = "Body";
	pos = m_body.getPos();
	size = m_body.getShape().getDims();
	scale = m_body.getScale();
	angle = RadToDeg(m_body.getAngle());
}

void PartAnimEditor::select(glm::vec2 point)
{
	int selected = -1;
	int depth = m_parent.isCtrlPressed() ? DepthType::DEPTH_CLOUD : 0;
	for (unsigned int i = 0; i < m_body.getParts().size(); ++i) {
		Part& part = m_body.getPart(i);
		if (MathUtils::isPointInsideShape(point, part.getDrawShape()) &&
			((m_parent.isCtrlPressed() && part.getSprite().depth <= depth) || 
			(!m_parent.isCtrlPressed() && part.getSprite().depth >= depth))) {
			depth = part.getSprite().depth;
			selected = i;
		}
	}
	if (selected >= 0) {
		m_selectedPartIndex = selected;
	}
}

void PartAnimEditor::drag(glm::vec2 delta, glm::vec2 point)
{
	if (m_selectedPartIndex >= 0 && m_selectedStepIndex >= 0) {
		StepData& step = m_clip.m_moves[m_selectedStepIndex];
		int jointIndex = m_body.getPart(m_selectedPartIndex).getParentJoint();
		if (jointIndex < 0) return;

		TrackData* track = step.findTrack(jointIndex);
		if (!track) {
			m_animator.addTrack(m_clip, m_selectedStepIndex, jointIndex);
			track = step.findTrack(jointIndex);
		}
		if (!track) return;
		setSelectedTrack(step.getTrackIndex(track));

		MoveChange deltaChange;
		if (m_parent.isActiveTool(ToolType::MOVE)) {
			deltaChange.pos = delta;
		}
		else if (m_parent.isActiveTool(ToolType::ROTATE)) {
			float angle = (std::abs(delta.x) > std::abs(delta.y)) ? delta.x : delta.y;
			deltaChange.angle = DegToRad(angle);
		}
		else if (m_parent.isActiveTool(ToolType::RESIZE)) {
			deltaChange.scale = delta * 0.01f;
			if (deltaChange.scale.x != deltaChange.scale.y) {
				deltaChange.scale.y = deltaChange.scale.x;
			}
		}
		if (!deltaChange.isNull()) {
			Move2D move(deltaChange.pos.x, deltaChange.pos.y, deltaChange.angle);
			m_body.getJoint(jointIndex).correctValue(move);
			deltaChange.pos = move.pos;
			deltaChange.angle = move.a;
			track->target += deltaChange;
			m_animator.applyJoint(m_body, m_selectedStepIndex, jointIndex);
		}
	}
}

void PartAnimEditor::setSelectedStep(int index)
{
	if (index >= 0 && index < (int)m_clip.m_moves.size()) {
		m_selectedStepIndex = index;
		m_selectedJointIndex = -1;
		m_selectedTrackIndex = -1;
		m_selectedPartIndex = -1;
		m_animator.apply(m_body, (uint16_t)m_selectedStepIndex);
	}
	else {
		m_selectedStepIndex = -1;
		m_selectedJointIndex = -1;
		m_selectedTrackIndex = -1;
		m_selectedPartIndex = -1;
	}
}

void PartAnimEditor::setSelectedTrack(int index)
{
	if (m_selectedStepIndex >=0 && index >= 0 && 
		index < (int)m_clip.m_moves[m_selectedStepIndex].tracks.size()) {
		m_selectedTrackIndex = index;
		m_selectedJointIndex = -1;
		m_selectedPartIndex = m_body.getJoint(m_clip.m_moves[m_selectedStepIndex].tracks[index].id).child;
	}
	else {
		m_selectedTrackIndex = -1;
		m_selectedPartIndex = -1;
		m_selectedJointIndex = -1;
	}
}

