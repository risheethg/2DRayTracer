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

    virtual void SubmitDrawCommand() = 0;
    virtual void OnUpdate() = 0;

private:
    glm::vec3 m_Position;
    glm::mat4 m_ModelMatrix;
};
