#pragma once

#include "Application/Events/Event.h"
#include "Core/MouseCodes.h"

namespace RayTracer {
// defines all mouse events in one class (intermediate base class as it inherits from Event and no need to call all unecessary callls)
    class  MouseMovedEvent: public Event
    {
    public:
        MouseMovedEvent(const float x, const float y) //class with floating coordinates for position of mouse
        : m_MouseX(x), m_MouseY(y) {}
        float GetX() const { return m_MouseX; } //to get the coordinates
        float GetY() const { return m_MouseY; }
        
        std::string ToString() const override
        {
            //printing the mouse coordinates
            std::stringstream ss;
            ss << "MouseMovedEvent: " << m_MouseX << ", " << m_MouseY;
            return ss.str();
        }
        EVENT_CLASS_TYPE(MouseMoved)
        EVENT_CLASS_CATEGORY(EventCategoryMouse|EventCategoryInput)
    private:
        float m_MouseX, m_MouseY;
    };

    class MouseScrolledEvent: public Event
    {
    public:
        MouseScrolledEvent(const float xOffset, const float yOffset)
        : m_XOffset(x),m_YOffset(y) {} //offset: It represents how much the mouse wheel (or trackpad scroll) moved since the last frame/event. X for horizontal y for vertical
        float GetXOffset() const { return m_XOffset; }
        float GetYOffset() const { return m_YOffset; }
        
        std::string ToString() const override
        {
            std::stringstream ss;
            ss << "MouseScrolledEvent:" << m_XOffset << "," << m_YOffest;
            return ss.str();
        }
        EVENT_CLASS_TYPE(MouseScrolled)
        EVENT_CLASS_CATEGORY(EventCategoryMouse|EventCategoryInput)
    private:
        float m_XOffset,m_YOffset;
    };

    class MouseButtonEvent : public Event
    {
    public:
        MouseCode GetMouseButton() const { return m_Button; }
        
        EVENT_CLASS_CATEGORY(EventCategoryMouse | EventCategoryInput | EventCategoryMouseButton)
    protected:
        MouseButtonEvent(const MouseCode button)
            : m_Button(button) {}
        
        MouseCode m_Button;
    };

    class MouseButtonPressedEvent : public MouseButtonEvent
    {
    public:
        MouseButtonPressedEvent(const MouseCode button)
        : MouseButtonEvent(button) {}
        
        std::string ToString() const override
        {
            std::stringstream ss;
            ss << "MouseButtonPressedEvent: " << m_Button;
            return ss.str();
        }
        
        EVENT_CLASS_TYPE(MouseButtonPressed)
    };

    class MouseButtonReleasedEvent : public MouseButtonEvent
    {
    public:
        MouseButtonReleasedEvent(const MouseCode button)
        : MouseButtonEvent(button) {}
        std::string ToString() const override
        {
            std::strinstream ss;
            ss << "MouseButtonReleasedEvent: " <<m_Button;
            return ss.str();
        }
        EVENT_CLASS_TYPE(MouseButtonPressed)
    };
}
        

