//
//  Scene.h
//  2DRayTracer
//
//  Created by Pari Patankar on 05/11/25.
//

#pragma once
#include "Application/Core/Agents/Agent.h"
#include "Application/Core/Agents/Listener.h"
#include "Application/Core/Agents/Wall.h"
#include "Application/Core/Agents/Source.h"
#include "Application/Core/Timestep.h"

class Scene
{
public:
    Scene() = default; // Default constructor
    
    // --- Methods for the SceneLoader to use ---

    void OnUpdate(Timestep ts);

    // Add methods create the agent and store it in our polymorphic list
    void addWall(const glm::vec2& p1, const glm::vec2& p2);
    void addSource(const glm::vec2& pos);
    void addListener(const glm::vec2& pos);

    // --- Methods for the Ray Tracer to use ---

    // Get ALL agents for polymorphic operations (like ray intersections)
    const std::vector<IAgent*>& getAllAgents() const {
        return m_allAgents;
    }
    
    //// Getters for specific types. These will filter the main list.
    //// Note: They return pointers, as the Scene owns the objects.
    std::vector<const Wall*> getWalls() const;
    std::vector<const SoundSource*> getSources() const;
    const Listener* getListener() const; // Assuming only one listener

private:
    // This is the ONLY list we need. It's the "single source of truth".
    // It owns all the agent objects.
    std::vector<IAgent*> m_allAgents;
};
