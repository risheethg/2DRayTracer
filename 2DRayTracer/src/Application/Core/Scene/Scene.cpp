#include "pch.h"
#include "Scene.h"

Scene::Scene()
	: m_TicksPerSecond(DefaultTicksPerSecond), m_TickAccumulator(0.0f) {
}

Scene::~Scene() = default;

void Scene::SetTicksPerSecond(float ticksPerSecond) {
	m_TicksPerSecond = ticksPerSecond > 0.0f ? ticksPerSecond : DefaultTicksPerSecond;
}

Agent& Scene::AddAgent(std::unique_ptr<Agent> agent) {
	m_Agents.emplace_back(std::move(agent));
	return *m_Agents.back();
}

bool Scene::RemoveAgent(unsigned int id) {
	auto it = std::remove_if(m_Agents.begin(), m_Agents.end(), [id](const std::unique_ptr<Agent>& agent) {
		return agent->GetID() == id;
	});
	if (it == m_Agents.end()) {
		return false;
	}
	m_Agents.erase(it, m_Agents.end());
	return true;
}

void Scene::Update(Timestep ts, RenderCommandBuffer& renderCommandBuffer) {
	const float tickInterval = 1.0f / m_TicksPerSecond;
	m_TickAccumulator += ts.GetSeconds();
	while (m_TickAccumulator >= tickInterval) {
		Tick(renderCommandBuffer);
		m_TickAccumulator -= tickInterval;
	}

	SubmitRenderCommands(renderCommandBuffer);
}

void Scene::Tick(RenderCommandBuffer& renderCommandBuffer) {
	(void)renderCommandBuffer;
}

void Scene::SubmitRenderCommands(RenderCommandBuffer& renderCommandBuffer) {
	for (auto& agent : m_Agents) {
		RenderCommand command{ agent->GetTransformComponent(), agent->GetVisualComponent() };
		renderCommandBuffer.Submit(command);
	}
}
