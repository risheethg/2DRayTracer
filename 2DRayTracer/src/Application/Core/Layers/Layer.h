#pragma once

#include "Application/Core/Events/Event.h"

<<<<<<< Updated upstream
class Layer {
=======
class  Layer {
>>>>>>> Stashed changes
public:
	Layer(const std::string& name = "Layer");
	~Layer();
	
	virtual void OnAttach();
	virtual void OnDetach();
	virtual void OnUpdate();
	virtual void OnEvent(Event& event);

	inline const std::string& GetDebugName() const { return m_DebugName; }
protected:
	std::string m_DebugName;
};