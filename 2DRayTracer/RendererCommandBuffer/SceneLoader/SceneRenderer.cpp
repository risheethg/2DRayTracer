//
//  SceneRenderer.cpp
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//

#pragma once
#include "Vectors.h"
#include "SceneRenderer.h"
#include "RendererCommandBuffer.h"

class SceneRender {
public:
    void generateDrawCommands(const Vector::SimulationScene& scene, RendererCommandBuffer& buffer) {
        // 1. Create draw commands for walls
        //for loop is used cause there can be more than one walls
        for (const Vector::Wall& wall : scene.walls) {
            SceneRenderer::DrawLineCommand cmd = {wall.start, wall.end};
            buffer.push<DrawLineCommand>(wall.start, wall.end);
        }

        // 2. Create draw commands for source agents
        //for loop is used cause there can be more than one agents
        for (const Vector::SourceAgent& sourceagent : scene.agents){
            SceneRenderer::DrawCircleCommand cmd = {sourceagent.position, 5.0f}; // 5.0f is an example radius
            buffer.push<DrawCircleCommand>(sourceagent.position);
        }
        
        // 3. Create a special draw command for the listener
        //No for loop cause we only have one listener
        SceneRenderer::DrawCircleCommand listener = {scene.listenerPosition, 5.0f};
        buffer.push<DrawCircleCommand>(listener.center, listener.radius);
    }
};
