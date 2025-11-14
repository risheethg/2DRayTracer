#pragma once

#include "Event.h"

class KeyEvent : public Event {
public:
	KeyEvent(int keyCode) : m_KeyCode(keyCode) {}

	int GetKeyCode() const { return m_KeyCode; }

	EVENT_CLASS_CATEGORY(EventCategoryInput | EventCategoryKeyboard)
protected:
	int m_KeyCode;
};

class KeyPressedEvent : public KeyEvent {
public:
	KeyPressedEvent(int keyCode) : KeyEvent(keyCode) {}

	int GetKeyCode() const { return m_KeyCode; }

	std::string ToString() const override {
		std::stringstream ss;
		ss << "KeyPressedEvent : " << m_KeyCode;
		return ss.str();
	}

	EVENT_CLASS_TYPE(KeyPressed)
};

class KeyReleasedEvent : public KeyEvent {
public:
	KeyReleasedEvent(int keyCode) : KeyEvent(keyCode) {}

	int GetKeyCode() const { return m_KeyCode; }

	std::string ToString() const override {
		std::stringstream ss;
		ss << "KeyReleasedEvent : " << m_KeyCode;
		return ss.str();
	}

	EVENT_CLASS_TYPE(KeyReleased)
};

class KeyRepeatEvent : public KeyEvent {
public:
	KeyRepeatEvent(int keyCode) : KeyEvent(keyCode) {}

	int GetKeyCode() const { return m_KeyCode; }

	std::string ToString() const override {
		std::stringstream ss;
		ss << "KeyRepeatEvent : " << m_KeyCode;
		return ss.str();
	}

	EVENT_CLASS_TYPE(KeyRepeat)
};

