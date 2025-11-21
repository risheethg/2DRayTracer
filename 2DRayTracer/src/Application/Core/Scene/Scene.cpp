//
//  Scene.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#include "Scene.h"
#include <vector>

/// TODO: Look into ticks per second and implement the OnUpdate function that way.
void Scene::OnUpdate(Timestep ts) {
    for (auto agent : m_allAgents) {
        agent->OnUpdate(ts);
    }
}

void Scene::OnRender(Timestep ts) {
    for (auto agent : m_allAgents) {
        agent->OnRender(ts);
    }
}

// --- Add Methods (for the Loader) ---

void Scene::addWall(const glm::vec2& p1, const glm::vec2& p2) {
    // Create a new Wall object on the heap, managed by unique_ptr
    auto wall = std::make_unique<Wall>();
    wall->pointA = p1;
    wall->pointB = p2;
    // Move the unique_ptr into our main vector
    m_allAgents.push_back(std::move(wall));
}

void Scene::addSource(const glm::vec2& pos) {
    auto source = std::make_unique<SoundSource>();
    source->position = pos;
    m_allAgents.push_back(std::move(source));
}

void Scene::addListener(const glm::vec2& pos) {
    auto listener = std::make_unique<Listener>();
    listener->position = pos;
    m_allAgents.push_back(std::move(listener));
}

// --- Get Methods (Using getAgentType) ---

std::vector<const Wall*> Scene::getWalls() const {
    std::vector<const Wall*> walls;
    for (const auto& agentPtr : m_allAgents) {
        // 1. Check the type using the enum
        if (agentPtr->getAgentType() == IAgent::WALL) {
            // 2. We are sure it's a Wall, so static_cast is safe
            walls.push_back(static_cast<const Wall*>(agentPtr.get()));
        }
    }
    return walls;
}

std::vector<const SoundSource*> Scene::getSources() const {
    std::vector<const SoundSource*> sources;
    for (const auto& agentPtr : m_allAgents) {
        // 1. Check the type
        if (agentPtr->getAgentType() == IAgent::SOURCE) {
            // 2. Cast to the correct pointer type
            sources.push_back(static_cast<const SoundSource*>(agentPtr.get()));
        }
    }
    return sources;
}

const Listener* Scene::getListener() const {
    for (const auto& agentPtr : m_allAgents) {
        // 1. Check the type
        if (agentPtr->getAgentType() == IAgent::LISTENER) {
            // 2. Cast and return the first one found
            return static_cast<const Listener*>(agentPtr.get());
        }
    }
    return nullptr; // No listener in the scene
}
