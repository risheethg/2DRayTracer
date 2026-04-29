#include "pch.h"
#include "SceneLoader.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "Application/Agents/Wall.h"
#include "Application/Agents/Source.h"
#include "Application/Agents/Listener.h"

namespace {
	void WriteVec3(std::ostream& os, const glm::vec3& value) {
		os << "[" << value.x << "," << value.y << "," << value.z << "]";
	}

	bool TryReadNumber(const std::string& token, float& value) {
		char* end = nullptr;
		value = std::strtof(token.c_str(), &end);
		return end != token.c_str();
	}

	bool TryReadUnsigned(const std::string& token, unsigned int& value) {
		char* end = nullptr;
		unsigned long parsed = std::strtoul(token.c_str(), &end, 10);
		if (end == token.c_str()) {
			return false;
		}
		value = static_cast<unsigned int>(parsed);
		return true;
	}

	bool TryReadVec3(const std::string& token, glm::vec3& value) {
		float x = 0.0f, y = 0.0f, z = 0.0f;
		if (std::sscanf(token.c_str(), "[%f,%f,%f]", &x, &y, &z) == 3) {
			value = { x, y, z };
			return true;
		}
		return false;
	}

	struct AgentSnapshot {
		Agent::Type type{};
		unsigned int id{};
		TransformComponent transform;
		VisualComponent visual;
		glm::vec3 wallPointA{};
		glm::vec3 wallPointB{};
		unsigned int rays{};
	};
}

bool SceneLoader::Save(const Scene& scene, const std::string& filePath) const {
	std::ofstream file(filePath);
	if (!file.is_open()) {
		return false;
	}

	file << "{\n";
	file << "  \"ticksPerSecond\": " << scene.GetTicksPerSecond() << ",\n";
	file << "  \"agents\": [\n";

	const auto& agents = scene.GetAgents();
	for (size_t index = 0; index < agents.size(); ++index) {
		const auto& agent = agents[index];
		file << "    {\n";
		file << "      \"type\": \"";
		switch (agent->getAgentType()) {
		case Agent::WALL: file << "WALL"; break;
		case Agent::SOURCE: file << "SOURCE"; break;
		case Agent::LISTENER: file << "LISTENER"; break;
		}
		file << "\",\n";
		file << "      \"id\": " << agent->GetID() << ",\n";
		const auto& transform = agent->GetTransformComponent();
		const auto& visual = agent->GetVisualComponent();
		file << "      \"transform\": {\n";
		file << "        \"position\": ";
		WriteVec3(file, transform.m_Position);
		file << ",\n";
		file << "        \"scale\": " << transform.m_Scale << ",\n";
		file << "        \"rotation\": " << transform.m_Rotation << "\n";
		file << "      },\n";
		file << "      \"visual\": {\n";
		file << "        \"spriteColor\": ";
		WriteVec3(file, visual.m_SpriteColor);
		file << "\n";
		file << "      }";

		if (agent->getAgentType() == Agent::WALL) {
			const auto* wall = static_cast<const Wall*>(agent.get());
			file << ",\n      \"wall\": {\n";
			file << "        \"pointA\": ";
			WriteVec3(file, wall->GetPointA());
			file << ",\n";
			file << "        \"pointB\": ";
			WriteVec3(file, wall->GetPointB());
			file << "\n      }";
		} else if (agent->getAgentType() == Agent::SOURCE) {
			const auto* source = static_cast<const SoundSource*>(agent.get());
			file << ",\n      \"source\": {\n";
			file << "        \"rays\": " << source->GetRays() << "\n";
			file << "      }";
		}

		file << "\n    }";
		if (index + 1 < agents.size()) {
			file << ",";
		}
		file << "\n";
	}

	file << "  ]\n";
	file << "}\n";
	return true;
}

std::unique_ptr<Scene> SceneLoader::Load(const std::string& filePath) const {
	std::ifstream file(filePath);
	if (!file.is_open()) {
		return nullptr;
	}

	std::string contents((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
	if (contents.empty()) {
		return nullptr;
	}

	auto scene = std::make_unique<Scene>();
	const std::string ticksKey = "\"ticksPerSecond\":";
	auto ticksPos = contents.find(ticksKey);
	if (ticksPos != std::string::npos) {
		auto start = contents.find_first_of("0123456789.-", ticksPos + ticksKey.size());
		auto end = contents.find_first_not_of("0123456789.-", start);
		if (start != std::string::npos) {
			float ticks = 0.0f;
			if (TryReadNumber(contents.substr(start, end - start), ticks)) {
				scene->SetTicksPerSecond(ticks);
			}
		}
	}

	std::vector<AgentSnapshot> snapshots;
	std::size_t cursor = 0;
	while ((cursor = contents.find("\"type\":", cursor)) != std::string::npos) {
		AgentSnapshot snapshot{};
		auto typeStart = contents.find('"', cursor + 7);
		auto typeEnd = contents.find('"', typeStart + 1);
		if (typeStart == std::string::npos || typeEnd == std::string::npos) {
			break;
		}
		std::string typeValue = contents.substr(typeStart + 1, typeEnd - typeStart - 1);
		if (typeValue == "WALL") {
			snapshot.type = Agent::WALL;
		} else if (typeValue == "SOURCE") {
			snapshot.type = Agent::SOURCE;
		} else {
			snapshot.type = Agent::LISTENER;
		}

		auto idPos = contents.find("\"id\":", typeEnd);
		if (idPos != std::string::npos) {
			auto start = contents.find_first_of("0123456789", idPos);
			auto end = contents.find_first_not_of("0123456789", start);
			TryReadUnsigned(contents.substr(start, end - start), snapshot.id);
		}

		auto posPos = contents.find("\"position\":", typeEnd);
		if (posPos != std::string::npos) {
			auto start = contents.find('[', posPos);
			auto end = contents.find(']', start);
			if (start != std::string::npos && end != std::string::npos) {
				TryReadVec3(contents.substr(start, end - start + 1), snapshot.transform.m_Position);
			}
		}
		auto scalePos = contents.find("\"scale\":", typeEnd);
		if (scalePos != std::string::npos) {
			auto start = contents.find_first_of("0123456789.-", scalePos);
			auto end = contents.find_first_not_of("0123456789.-", start);
			TryReadNumber(contents.substr(start, end - start), snapshot.transform.m_Scale);
		}
		auto rotationPos = contents.find("\"rotation\":", typeEnd);
		if (rotationPos != std::string::npos) {
			auto start = contents.find_first_of("0123456789.-", rotationPos);
			auto end = contents.find_first_not_of("0123456789.-", start);
			TryReadNumber(contents.substr(start, end - start), snapshot.transform.m_Rotation);
		}
		auto colorPos = contents.find("\"spriteColor\":", typeEnd);
		if (colorPos != std::string::npos) {
			auto start = contents.find('[', colorPos);
			auto end = contents.find(']', start);
			if (start != std::string::npos && end != std::string::npos) {
				TryReadVec3(contents.substr(start, end - start + 1), snapshot.visual.m_SpriteColor);
			}
		}

		auto wallPos = contents.find("\"wall\":", typeEnd);
		if (wallPos != std::string::npos && wallPos < contents.find("}\n    }", typeEnd)) {
			auto pointAPos = contents.find("\"pointA\":", wallPos);
			if (pointAPos != std::string::npos) {
				auto start = contents.find('[', pointAPos);
				auto end = contents.find(']', start);
				if (start != std::string::npos && end != std::string::npos) {
					TryReadVec3(contents.substr(start, end - start + 1), snapshot.wallPointA);
				}
			}
			auto pointBPos = contents.find("\"pointB\":", wallPos);
			if (pointBPos != std::string::npos) {
				auto start = contents.find('[', pointBPos);
				auto end = contents.find(']', start);
				if (start != std::string::npos && end != std::string::npos) {
					TryReadVec3(contents.substr(start, end - start + 1), snapshot.wallPointB);
				}
			}
		}

		auto sourcePos = contents.find("\"source\":", typeEnd);
		if (sourcePos != std::string::npos && sourcePos < contents.find("}\n    }", typeEnd)) {
			auto raysPos = contents.find("\"rays\":", sourcePos);
			if (raysPos != std::string::npos) {
				auto start = contents.find_first_of("0123456789", raysPos);
				auto end = contents.find_first_not_of("0123456789", start);
				TryReadUnsigned(contents.substr(start, end - start), snapshot.rays);
			}
		}

		snapshots.push_back(snapshot);
		cursor = typeEnd;
	}

	for (const auto& snapshot : snapshots) {
		std::unique_ptr<Agent> agent;
		switch (snapshot.type) {
		case Agent::WALL: {
			auto wall = std::make_unique<Wall>();
			wall->SetPoints(snapshot.wallPointA, snapshot.wallPointB);
			agent = std::move(wall);
			break;
		}
		case Agent::SOURCE: {
			auto source = std::make_unique<SoundSource>();
			source->SetRays(snapshot.rays);
			agent = std::move(source);
			break;
		}
		case Agent::LISTENER:
		default:
			agent = std::make_unique<Listener>();
			break;
		}

		agent->SetID(snapshot.id);
		auto& transform = agent->GetTransformComponent();
		auto& visual = agent->GetVisualComponent();
		transform.m_Position = snapshot.transform.m_Position;
		transform.m_Scale = snapshot.transform.m_Scale;
		transform.m_Rotation = snapshot.transform.m_Rotation;
		visual.m_SpriteColor = snapshot.visual.m_SpriteColor;
		scene->AddAgent(std::move(agent));
	}

	return scene;
}
