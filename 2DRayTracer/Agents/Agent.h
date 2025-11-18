//
//  Agent.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"

class IAgent
{
public:
    enum Type {WALL, SOURCE, LISTENER};
    virtual ~IAgent()=default;
    virtual Type getAgentType() const=0;
};
