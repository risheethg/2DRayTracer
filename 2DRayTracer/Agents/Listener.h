//
//  Listener.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"

class Listener: public IAgent
{
public:
    glm::vec2 position;
    IAgent::Type getAgentType() const override{return IAgent::LISTENER;}
};

