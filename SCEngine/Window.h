#pragma once

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace sc
{
	class Window
	{
	public:
		Window()
		{
			Data.width = 800;
			Data.height = 600;
			Data.title = "SCEngine";
		}

		Window(GLuint w, GLuint h, const char* t)
		{
			Data.width = w;
			Data.height = h;
			Data.title = t;
		}

		~Window()
		{
			if (Data.window)
			{
				glfwDestroyWindow(Data.window);
			}
			glfwTerminate();
		}

		int Init()
		{
			// Initialize GLFW
			if (!glfwInit())
			{
				std::cerr << "Failed to initialize GLFW" << std::endl;
				glfwTerminate();
				return 1;
			}

			// Set GLFW properties
			glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
			glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
			glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
			glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

			// Create window
			Data.window = glfwCreateWindow(Data.width, Data.height, Data.title, nullptr, nullptr);
			if (!Data.window)
			{
				std::cerr << "Failed to create a window" << std::endl;
				glfwTerminate();
				return 1;
			}

			// Get the buffer size information
			glfwGetFramebufferSize(Data.window, &Data.bufferWidth, &Data.bufferHeight);

			// Set the context for GLEW to use
			glfwMakeContextCurrent(Data.window);

			// Allow modern extension features
			glewExperimental = GL_TRUE;

			// Initialize GLEW
			if (glewInit() != GLEW_OK)
			{
				std::cerr << "Failed to initialize GLEW" << std::endl;
				glfwDestroyWindow(Data.window);
				glfwTerminate();
				return 1;
			}

			// Enable depth
			glEnable(GL_DEPTH_TEST);

			// Set up the viewport size
			glViewport(0, 0, Data.bufferWidth, Data.bufferHeight);
			glfwSetWindowUserPointer(Data.window, this);

			return 0;
		}

		int ShouldClose() { return glfwWindowShouldClose(Data.window); }
		void SwapBuffers() { glfwSwapBuffers(Data.window); }
		
		GLFWwindow* GetWindow() { return Data.window; }
		float GetAspectRatio() { return (float)Data.bufferWidth / Data.bufferHeight; }

	private:
		// Window properties
		struct
		{
			GLFWwindow* window;
			GLuint width, height;
			const char* title;

			int bufferWidth, bufferHeight;
		}Data;
	};
}