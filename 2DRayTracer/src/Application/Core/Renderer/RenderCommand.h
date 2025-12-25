#pragma once

#include "Application/Core/Agents/TransformComponent.h"
#include "Application/Core/Agents/VisualComponent.h"

struct RenderCommand {
	TransformComponent& tc;
	VisualComponent& vc;
};