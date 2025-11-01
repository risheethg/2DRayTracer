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
#include "RendererCommand.h"

class SceneRender {
public:
    void generateDrawCommands(const Vector::SimulationScene& scene, RendererCommandBuffer& buffer) {
        // 1. Create draw commands for walls
        //for loop is used cause there can be more than one walls
        for (const Vector::Wall& wall : scene.walls) {
            buffer.push<DrawLineCommand>(wall.start, wall.end);
        }

        // 2. Create draw commands for source agents
        //for loop is used cause there can be more than one agents
        for (const Vector::SourceAgent& sourceagent : scene.agents){
            buffer.push<DrawCircleCommand>(sourceagent.position, 5.0f);
        }
        
        // 3. Create a special draw command for the listener
        //No for loop cause we only have one listener
        buffer.push<DrawCircleCommand>(scene.ListenerPosition, 5.0f);
    }
};
