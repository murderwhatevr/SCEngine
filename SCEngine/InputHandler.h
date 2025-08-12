#pragma once

#include <GLFW/glfw3.h>

#include <unordered_map>
#include <string>

#include "Window.h"
#include "Command.h"

namespace sc
{
	class InputHandler
	{
	public:
		InputHandler(Window& window)
			: m_Window(window), m_FirstMouse(true), m_LastX(0), m_LastY(0) {}

		void PrintDebug(const std::string& message) const 
		{
			std::cout << "[DEBUG] " << message << std::endl;
		}

		// Bind a key to a command
		void BindCommand(int key, Command* command)
		{
			m_CommandMap[key] = command;
		}

		// Call each frame
		void HandleInput(float dt)
		{
			GLFWwindow* glfwWin = m_Window.GetWindow();

			for (auto& [key, command] : m_CommandMap)
			{
				if (glfwGetKey(glfwWin, key) == GLFW_PRESS)
				{
					if (command)
						command->Execute(dt);
				}
			}

			// Update mouse delta for caller
			double xpos, ypos;
			glfwGetCursorPos(glfwWin, &xpos, &ypos);

			if (m_FirstMouse)
			{
				m_LastX = xpos;
				m_LastY = ypos;
				m_FirstMouse = false;
			}

			m_MouseDeltaX = xpos - m_LastX;
			m_MouseDeltaY = m_LastY - ypos;

			m_LastX = xpos;
			m_LastY = ypos;
		}

		bool IsFirstMouse() const { return m_FirstMouse; }
		void ResetFirstMouse() { m_FirstMouse = true; }

		// Get mouse movement
		float GetMouseDeltaX() const { return static_cast<float>(m_MouseDeltaX); }
		float GetMouseDeltaY() const { return static_cast<float>(m_MouseDeltaY); }

		// Check mouse button states
		bool IsMouseButtonPressed(int button) const
		{
			return glfwGetMouseButton(m_Window.GetWindow(), button) == GLFW_PRESS;
		}

		// Check key states
		bool IsKeyPressed(int key) const
		{
			return glfwGetKey(m_Window.GetWindow(), key) == GLFW_PRESS;
		}
	
	private:
		Window& m_Window;
		std::unordered_map<int, Command*> m_CommandMap;

		// Mouse tracking
		bool m_FirstMouse;
		double m_LastX, m_LastY;
		double m_MouseDeltaX, m_MouseDeltaY;
	};
}