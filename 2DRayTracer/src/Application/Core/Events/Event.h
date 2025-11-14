#pragma once

#include "Application/pch.h"

#define BIT(x) (1<<x)



// Events in Hazel are currently blocking, meaning when an event occurs it
// immediately gets dispatched and must be dealt with right then an there.
// For the future, a better strategy might be to buffer events in an event
// bus and process them during the "event" part of the update stage.
enum class EventType
{
    None=0,
    WindowClose, WindowResize, WindowFocus, WindowLostFocus, WindowMoved,
    MouseButtonPressed, MouseButtonReleased, MouseMoved, MouseScrolled,
    KeyPressed, KeyReleased, KeyRepeat
};

enum EventCategory
{
    None=0,
    EventCategoryApplication = BIT(0),
    EventCategoryInput =       BIT(1),
    EventCategoryMouse =       BIT(2),
    EventCategoryMouseButton = BIT(3),
    EventCategoryKeyboard =    BIT(4)
};

//The Macro events used in other class so that we dont need to call them each time
//static: so that we dont need any instance of event class type
//virtual: so that a particular event or pointer to event returns the type it is (mainly used in dispatcher)
#if defined (__APPLE__)
    #define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::type; }\
                                    virtual EventType GetEventType() const override { return GetStaticType(); }\
                                    virtual const char* GetName() const override { return #type; }
#elif defined (_MSC_VER)
#define EVENT_CLASS_TYPE(type) static EventType GetStaticType() { return EventType::##type; }\
                                    virtual EventType GetEventType() const override { return GetStaticType(); }\
                                    virtual const char* GetName() const override { return #type; }
#endif

#define EVENT_CLASS_CATEGORY(category) virtual int GetCategoryFlags() const override { return category; }

class Event
{
    friend class EventDispatcher;
public:
    virtual EventType GetEventType() const = 0; //returns the specific type of event(ex:Mouseclicked)
    virtual const char* GetName() const = 0;  //returns the string name of event happened
    virtual int GetCategoryFlags() const = 0;  //returns the flag whether the event happened or not?
    virtual std::string ToString() const { return GetName(); } //converts to string and returns the name of event
        
    bool IsInCategory(EventCategory category)
    {
        return GetCategoryFlags() & category; //changes the flag if particular event is in category along with returning that category
    }

    bool m_Handled=false;
};

class EventDispatcher
    {
     template<typename T>
     using EventFn = std::function<bool(T&)>;
    public:
        EventDispatcher(Event& event)
            : m_Event(event)
        {
        }
            
        // F will be deduced by the compiler
        //template to check the event properly
        template<typename T>
        bool Dispatch(EventFn<T> func)
        {
            if (m_Event.GetEventType() == T::GetStaticType()) //to check if the event type is T
            {
                m_Event.m_Handled = func(*(T*)&m_Event);
                return true;
            }
            return false;
        }
    private:
        Event& m_Event;
    };

    inline std::ostream& operator<<(std::ostream& os, const Event& e)
    {
        return os << e.ToString();
    }

