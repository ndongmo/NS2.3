#include "EmitterEditor.h"
#include "EditorGui.h"
#include "ObjectManager.h"
#include "EntityRenderer.h"
#include "LightRenderer.h"

EmitterEditor::EmitterEditor(EditorGui& parent) :
	AbstractEditor(parent, m_emitter)
{
	m_emitterParticle.init(50, 1, 2.0f);
}

bool EmitterEditor::create(const std::string& path, unsigned int type)
{
	m_emitter = Emitter();
	m_emitter.setPath(path);
	return true;
}

void EmitterEditor::update()
{
	m_emitter.pos = m_parent.getScreenCenter();
	if (m_emitter.light) m_ambient = glm::vec3(0.1f);
	else m_ambient = glm::vec3(1.0f);
}

void EmitterEditor::onDraw()
{
	/* Creation Background Group */
	if (ImGui::BeginChild("Background", ImVec2(0.0f, 80.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Background");
		ImGui::Separator();
		if (ImGui::Checkbox("Light Emitter", &m_emitter.light)) {
			m_parent.setNeedToSave(true);
		}
		if (m_emitter.light) {
			ImGui::ColorEdit3("Background", &m_ambient.x);
		}
	}
	ImGui::EndChild();
	/* Creation Emitter Properties Group */
	if (ImGui::BeginChild("Emitter Properties", ImVec2(0.0f, 105.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Emitter Properties");
		ImGui::Separator();
		if (ImGui::DragFloat("Life time", &m_emitter.emitLife, 1.0f, -1, 0.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat("Step time", &m_emitter.emitStep, 1.0f, 10.0f, 0.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragInt2("Particles range", &m_emitter.emitRange.x, 1, 1, 1000)) {
			m_parent.setNeedToSave(true);
		}
	}
	ImGui::EndChild();
	/* Creation Particle Properties Group */
	if (ImGui::BeginChild("Particle Properties", ImVec2(0.0f, 0.0f), ImGuiChildFlags_Borders)) {
		ImGui::Text("Particle Properties");
		ImGui::Separator();
		if (ImGui::DragFloat("Life spam", &m_emitter.life, 1.0f, 10.0f, 0.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat("Angle", &m_emitter.angle, 1.0f, 0.0f, 360.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat("Angular flow", &m_emitter.angleFlow, 1.0f, 0.0f, 360.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat2("Size range", &m_emitter.sizeRange.x, 1.0f, 0.0f, 0.0f, "%.f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat2("Velocity x range", &m_emitter.velXRange.x, 1.0f, 0.0f, 0.0f, "%.1f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragFloat2("Velocity y range", &m_emitter.velYRange.x, 1.0f, 0.0f, 0.0f, "%.1f")) {
			m_parent.setNeedToSave(true);
		}
		if (ImGui::DragInt2("Texture [W, H]", &m_emitter.texDims.x, 1, 1, 100)) {
			m_parent.setNeedToSave(true);
		}
		m_parent.drawEnum(m_emitter.depthRange.x, TypeHelper::depthTypes, "Depth Start");
		m_parent.drawEnum(m_emitter.depthRange.y, TypeHelper::depthTypes, "Depth End");
		m_parent.drawColor(m_emitter.startColor, "Start color");
		m_parent.drawColor(m_emitter.endColor, "End color");
		if (m_parent.drawTexture(m_emitter.texture)) {
			m_emitter.texDims.x = m_emitter.texDims.y = 1;
		}
	}
	ImGui::EndChild();
}

std::string EmitterEditor::getName() const
{
	return "Emitter Editor";
}

bool EmitterEditor::load(const std::string& path)
{
	return m_parent.getObjectManager().loadUnique(path, m_emitter);
}

bool EmitterEditor::save()
{
	return m_parent.getObjectManager().save(m_emitter.getPath(), m_emitter);
}

void EmitterEditor::draw(EntityRenderer& renderer, const glm::vec4& box)
{
	if (!m_emitter.light && m_parent.onSimulation()) {
		m_emitterParticle.draw(renderer.getSpriteBatch(), box);
	}
}

void EmitterEditor::draw(LightRenderer& renderer, const glm::vec4& box)
{
	if (m_emitter.light && m_parent.onSimulation()) {
		m_emitterParticle.draw(renderer.getSpriteBatch(), box);
	}
}

void EmitterEditor::drawDebug(EntityRenderer& renderer, const glm::vec4& box)
{
	m_emitter.drawDebug(renderer.getDebugRenderer(), renderer.getDebugColor());
}

void EmitterEditor::startSimulation()
{
	m_emitter.setIndex(m_emitterParticle.add(m_emitter));
}

void EmitterEditor::stopSimulation()
{
	m_emitterParticle.stop(m_emitter.getIndex());
}

void EmitterEditor::simulate(float deltaTime)
{
	m_emitterParticle.update(deltaTime);
}

void EmitterEditor::getInfo(std::string& name, glm::vec2& pos, glm::vec2& size, glm::vec2& scale, float& angle)
{
	name = "EMITTER";
	pos = m_emitter.pos;
	size = m_emitter.sizeRange;
	angle = m_emitter.angle;
}

void EmitterEditor::drag(glm::vec2 delta, glm::vec2 point)
{
	m_emitter.pos = point;
	auto* e = m_emitterParticle.getEmitter(m_emitter.getIndex());
	if (e != nullptr) {
		e->pos = point;
	}
}
