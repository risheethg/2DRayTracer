#pragma once

#include "Application/Core/Scene/Scene.h"

class SceneLoader {
public:
	bool Save(const Scene& scene, const std::string& filePath) const;
	std::unique_ptr<Scene> Load(const std::string& filePath) const;
};
