//
//  Listener.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"

class Listener: public Agent
{
public:
    Agent::Type getAgentType() const override{return Agent::LISTENER;}
    /// More class based stuff.
};

