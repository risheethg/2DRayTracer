#pragma once

#include "Application/Core/Events/Event.h"
#include "Application/Core/Timestep.h"

class Layer {
public:
	Layer(const std::string& name = "Layer");
	~Layer();
	
	virtual void OnAttach();
	virtual void OnDetach();
	virtual void OnUpdate(Timestep ts);
	virtual void OnEvent(Event& event);

    virtual void OnImGuiRender();
    
	inline const std::string& GetDebugName() const { return m_DebugName; }
protected:
	std::string m_DebugName;
};
