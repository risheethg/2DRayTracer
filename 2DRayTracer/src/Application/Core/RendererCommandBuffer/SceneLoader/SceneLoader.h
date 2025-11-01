//
//  SceneLoader.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//
#pragma once
#include "Vectors.h"
#include <string>

class RT_API SceneLoader{
public:
    static Vector::SimulationScene loadFromFile(const std::string& filepath);
};
