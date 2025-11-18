//
//  SceneLoader.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once

#include <string>
#include "Scene.h"

class SceneLoader
{
public:
    static Scene loadFromFile(const std::string& filepath);
};
