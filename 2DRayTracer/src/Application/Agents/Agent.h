//
//  Agent.h
//  2DRayTracer
//
//  Created by Pari Patankar on 06/11/25.
//

#pragma once
#include "Primitives/TransformComponent.h"
#include "Primitives/VisualComponent.h"

class Agent
{
public:
    enum Type {WALL, SOURCE, LISTENER};
    Agent() : m_Id(++s_NextId) {}
    virtual ~Agent()=default;
    virtual Type getAgentType() const = 0;

    virtual unsigned int GetID() const { return m_Id; }
    void SetID(unsigned int id) {
        m_Id = id;
        if (id >= s_NextId) {
            s_NextId = id + 1;
        }
    }

    virtual TransformComponent& GetTransformComponent() { return m_TransformComponent; }
    virtual const TransformComponent& GetTransformComponent() const { return m_TransformComponent; }
    virtual VisualComponent& GetVisualComponent() { return m_VisualComponent; }
    virtual const VisualComponent& GetVisualComponent() const { return m_VisualComponent; }
protected:
    TransformComponent m_TransformComponent;
    VisualComponent m_VisualComponent;
    unsigned int m_Id;
    inline static unsigned int s_NextId = 0;
};
