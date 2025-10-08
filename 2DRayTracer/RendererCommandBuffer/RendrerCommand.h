//
//  RendrerCommand.h
//  2DRayTracer
//
//  Created by Pari Patankar on 08/10/25.
//
//It is common command buffer
#pragma once
#include "Vector2D"

struct IRendererCommand{
    virtual ~IRendererCommand()=default;
};

struct DrawLineCommand: public IRendererCommand{
    Vector2D start,end;
};
struct DrawCircleCommand: public IRendererCommand{
    Vector2D centre;
    float radius; 
};
