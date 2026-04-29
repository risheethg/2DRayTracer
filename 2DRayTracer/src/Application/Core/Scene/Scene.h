#pragma once

#include "Application/Core/Timestep.h"
#include "Application/Agents/Agent.h"
#include "Application/Core/Renderer/RenderCommandBuffer.h"

class Scene {
public:
	static constexpr float DefaultTicksPerSecond = 20.0f;

	Scene();
	~Scene();

	void Update(Timestep ts, RenderCommandBuffer& renderCommandBuffer);

	Agent& AddAgent(std::unique_ptr<Agent> agent);
	bool RemoveAgent(unsigned int id);

	const std::vector<std::unique_ptr<Agent>>& GetAgents() const { return m_Agents; }
	float GetTicksPerSecond() const { return m_TicksPerSecond; }

	void SetTicksPerSecond(float ticksPerSecond);

private:
	void Tick(RenderCommandBuffer& renderCommandBuffer);
	void SubmitRenderCommands(RenderCommandBuffer& renderCommandBuffer);

	std::vector<std::unique_ptr<Agent>> m_Agents;
	float m_TicksPerSecond;
	float m_TickAccumulator;
};
