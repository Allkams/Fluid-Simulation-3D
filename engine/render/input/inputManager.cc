#include "config.h"
#include "inputManager.h"
#include "GLFW/glfw3.h"

namespace InputSystem
{
	struct HIDState
	{
		Keyboard keyboard;
		Mouse mouse;
	};

	static HIDState* hid = nullptr;

	void InputHandler::CreateHandler()
	{
		if (hid == nullptr)
		{
			hid = new HIDState();
		}
	}

	void InputHandler::BeginFrame()
	{
		for (int i = 0; i < Key::Code::NumKeyCodes; i++)
		{
			if (hid->keyboard.released[i])
			{
				hid->keyboard.held[i] = false;
			}

			hid->keyboard.pressed[i] = false;
			hid->keyboard.released[i] = false;
		}

		for (int i = 0; i < Mouse::ButtonKeys::NumButtonKeys; i++)
		{
			if (hid->mouse.released[i])
			{
				hid->mouse.held[i] = false;
			}

			hid->mouse.pressed[i] = false;
			hid->mouse.released[i] = false;
		}

		hid->mouse.delta = glm::vec2(0);
		hid->mouse.previousPosition = hid->mouse.position;
	}

	void InputHandler::HandleKeyEvent(int32 key, int32 scancode, int32 action, int32 mods)
	{
		if (action == GLFW_PRESS)
		{
			Key::Code code = Key::FromGLFW(key);
			if(code >= Key::Code::NumKeyCodes)
			{
				return;
			}
			hid->keyboard.pressed[code] = true;
			hid->keyboard.held[code] = true;

			if (code == Key::Code::LeftControl || code == Key::Code::RightControl)
			{
				hid->keyboard.pressed[Key::Code::Control] = true;
				hid->keyboard.held[Key::Code::Control] = true;
			}
			else if (code == Key::Code::LeftShift || code == Key::Code::RightShift)
			{
				hid->keyboard.pressed[Key::Code::Shift] = true;
				hid->keyboard.held[Key::Code::Shift] = true;
			}
			else if (code == Key::Code::LeftAlt || code == Key::Code::RightAlt)
			{
				hid->keyboard.pressed[Key::Code::Alt] = true;
				hid->keyboard.held[Key::Code::Alt] = true;
			}
		}
		else if (action == GLFW_RELEASE)
		{
			Key::Code code = Key::FromGLFW(key);
			hid->keyboard.released[code] = true;

			if (code == Key::Code::LeftControl || code == Key::Code::RightControl)
			{
				hid->keyboard.released[Key::Code::Control] = true;
			}
			else if (code == Key::Code::LeftShift || code == Key::Code::RightShift)
			{
				hid->keyboard.released[Key::Code::Shift] = true;
			}
			else if (code == Key::Code::LeftAlt || code == Key::Code::RightAlt)
			{
				hid->keyboard.released[Key::Code::Alt] = true;
			}
		}
	}

	void InputHandler::HandleMousePressEvent(int32 button, int32 action, int32 mods)
	{

		if(button >= Mouse::ButtonKeys::NumButtonKeys) {return;}

		if (action == GLFW_PRESS)
		{
			hid->mouse.pressed[button] = true;
			hid->mouse.held[button] = true;
		}
		else if (action == GLFW_RELEASE)
		{
			hid->mouse.released[button] = true;
		}
	}

	void InputHandler::HandleMouseMoveEvent(double x, double y)
	{
		hid->mouse.position = glm::vec2(x, y);
		hid->mouse.delta = hid->mouse.position - hid->mouse.previousPosition;
	}

	Keyboard* GetDefaultKeyboard()
	{
		assert(hid != nullptr);
		return &hid->keyboard;
	}

	Mouse* GetDefaultMouse()
	{
		assert(hid != nullptr);
		return &hid->mouse;
	}
}