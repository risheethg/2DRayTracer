//
//  SceneLoader.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//
#pragma once
#include "Vectors.h"
#include <string>

class  SceneLoader{
public:
    static Vector::SimulationScene loadFromFile(const std::string& filepath);
};
