//
//  SceneLoader.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//
#pragma once
#include "SceneLoader.h"
#include <nlohmann/json.hpp>
#include <fstream>


Vector::SimulationScene SceneLoader::loadFromFile(const std::string& filepath) {
    Vector::SimulationScene scene;
    
    // 1. Open, read, and parse the file
    std::ifstream file(filepath);
    nlohmann::json data = nlohmann::json::parse(file);
    
    // 2. Populate scene name
    scene.name = data["name"];
    
    // 3. Populate walls
    for (const auto& geom_json : data["geometry"]) {
        // Basic Validation: Ensure the object is a wall
        if (geom_json["type"] == "wall") {
            Vector::Wall wall;
            wall.start = { geom_json["start"][0], geom_json["start"][1] };
            wall.end = { geom_json["end"][0], geom_json["end"][1] };
            scene.walls.push_back(wall);
        }
    }
    
    // 4. Populate agents
    for (const auto& emitter_json : data["soundEmitters"]) {
        Vector::SourceAgent agent;
        agent.name = emitter_json["name"];
        agent.position = { emitter_json["position"][0], emitter_json["position"][1] };
        scene.agents.push_back(agent);
    }
    
    // 5. Populate the listener position
    scene.ListenerPosition = { data["listener"]["position"][0], data["listener"]["position"][1] };
    
    return scene;
};
