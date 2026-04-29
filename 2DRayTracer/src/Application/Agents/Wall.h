//
//  Wall.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "pch.h"
#include "Agent.h"

class Wall: public Agent
{
public:
    Agent::Type getAgentType() const override{ return Agent::WALL; }

    inline const glm::vec3& GetPointA() const { return m_PointA; }
    inline const glm::vec3& GetPointB() const { return m_PointB; }
    inline void SetPoints(const glm::vec3& pointA, const glm::vec3& pointB) {
        m_PointA = pointA;
        m_PointB = pointB;
    }
private:
    glm::vec3 m_PointA;
    glm::vec3 m_PointB;
};
