//
//  RendrerCommand.h
//  2DRayTracer
//
//  Created by Pari Patankar on 08/10/25.
//
//It is common command buffer
#pragma once
#include "Vectors.h"

struct IRendererCommand{
    virtual ~IRendererCommand()=default;
};

struct DrawLineCommand: public IRendererCommand{
    Vector::Vector2D start,end;
    DrawLineCommand(const Vector::Vector2D& s, const Vector::Vector2D& e)
            : start(s), end(e) {}
};
struct DrawCircleCommand: public IRendererCommand{
    Vector::Vector2D centre;
    float radius;
    DrawCircleCommand(const Vector::Vector2D& c, float r)
            : centre(c), radius(r) {}
};


DrawLineCommand A(Vector::Vector2D(2,10), Vector::Vector2D(5,9));
