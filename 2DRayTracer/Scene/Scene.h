//
//  Scene.h
//  2DRayTracer
//
//  Created by Pari Patankar on 05/11/25.
//

#pragma once
#include "Agent.h"
#include "Wall.h"
#include "Source.h"
#include "Listener.h"
#include <vector>
#include <memory>

class Scene
{
public:
    Scene() = default; // Default constructor
    
    // --- Methods for the SceneLoader to use ---

    // Add methods create the agent and store it in our polymorphic list
    void addWall(const glm::vec2& p1, const glm::vec2& p2);
    void addSource(const glm::vec2& pos);
    void addListener(const glm::vec2& pos);

    // --- Methods for the Ray Tracer to use ---

    // Get ALL agents for polymorphic operations (like ray intersections)
    const std::vector<std::unique_ptr<IAgent>>& getAllAgents() const {
        return m_allAgents;
    }
    
    // Getters for specific types. These will filter the main list.
    // Note: They return pointers, as the Scene owns the objects.
    std::vector<const Wall*> getWalls() const;
    std::vector<const SoundSource*> getSources() const;
    const Listener* getListener() const; // Assuming only one listener

private:
    // This is the ONLY list we need. It's the "single source of truth".
    // It owns all the agent objects.
    std::vector<std::unique_ptr<IAgent>> m_allAgents;
};
