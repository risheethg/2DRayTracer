//
//  Source.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"


class SoundSource: public IAgent
{
public:
    glm::vec2 position;
    int numRays = 360;
    IAgent::Type getAgentType() const override{return IAgent::SOURCE;}
};
