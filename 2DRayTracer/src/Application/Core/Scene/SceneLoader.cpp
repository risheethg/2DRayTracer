//
//  SceneLoader.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#include "SceneLoader.h"
#include "Scene.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>


Scene SceneLoader::loadFromFile(const std::string& filepath) {
    
    // Create an empty scene of type "Scene"
    Scene scene;
    
    std::ifstream file(filepath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open scene file: " + filepath);
    }
    
    nlohmann::json data;
    try {
         data = nlohmann::json::parse(file);
    } catch (nlohmann::json::parse_error& e) {
        throw std::runtime_error("Failed to parse JSON in file: " + filepath + "\n" + e.what());
    }
    
    // 1. Populate walls
    if (data.contains("geometry")) {
        for (const auto& geom_json : data["geometry"]) {
            if (geom_json.value("type", "") == "wall") {
                glm::vec2 start = { geom_json["start"][0], geom_json["start"][1] };
                glm::vec2 end = { geom_json["end"][0], geom_json["end"][1] };
                scene.addWall(start, end);
            }
        }
    }
    
    // 2. Populate sources
    if (data.contains("soundEmitters")) {
        for (const auto& emitter_json : data["soundEmitters"]) {
            glm::vec2 pos = { emitter_json["position"][0], emitter_json["position"][1] };
            scene.addSource(pos);
        }
    }
    
    // 3. Populate listener
    if (data.contains("listener")) {
        glm::vec2 listenerPos = { data["listener"]["position"][0], data["listener"]["position"][1] };
        scene.addListener(listenerPos);
    }
    
    return scene; 
};
