//
//  Source.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"


class SoundSource: public Agent
{
public:
    Agent::Type getAgentType() const override{return Agent::SOURCE;}

    inline unsigned int GetRays() const { return m_Rays; }
    inline void SetRays(const int rays) { m_Rays = rays; }

private:
    unsigned int m_Rays = 360;
};
