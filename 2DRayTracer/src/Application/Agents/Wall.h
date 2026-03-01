//
//  Wall.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"

class Wall: public IAgent
{
public:
    glm::vec2 pointA;
    glm::vec2 pointB;
    
    // A helper method might be useful for the simulation later
    glm::vec2 getNormal() const;
    
    IAgent::Type getAgentType() const override{return IAgent::WALL;}
};
