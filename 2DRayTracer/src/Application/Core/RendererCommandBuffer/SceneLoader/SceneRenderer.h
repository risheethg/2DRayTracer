//
//  SceneRenderer.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/10/25.
//
#pragma once

class RT_API SceneRenderer{
public:
    struct DrawLineCommand {
        Vector::Vector2D start, end;
        // color, thickness, etc.
    };
    
    struct DrawCircleCommand {
        Vector::Vector2D center;
        float radius;
        // color, etc.
    };
};
