#include <iostream>

#include "core.h"

int main()
{
	// Create delta time
	float deltaTime = 0.0f;
	float lastFrame = 0.0f;

	// Create and initialize window with input
	sc::Window mainWindow;
	if (!mainWindow.Init())
	{
		std::cerr << "Failed to initialize window!" << std::endl;
		return 1;
	}
	glfwSwapInterval(0); // Deactivate G-Sync

	sc::InputHandler input(mainWindow);

	// Create the shader
	sc::Shader shader;
	shader.CreateShader("shaders/default.vert", "shaders/default.frag");
	if (shader.GetID() == 0)
	{
		std::cerr << "Failed to load shader!" << std::endl;
		return 1;
	}

	// Create the cube mesh
	sc::Geometry cube;
	cube.CreateCube();

	// Create the camera
	sc::EditorCamera editorCamera(&mainWindow);
	editorCamera.CreateCamera();

	// Main loop
	while (!mainWindow.ShouldClose())
	{
		// Get current time
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// Clear color
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Get user input
		glfwPollEvents();
		input.HandleInput(deltaTime);

		// Activate shader
		shader.UseShader();

		// Update camera
		editorCamera.UpdateFlyCamera(input, mainWindow.GetWindow(), deltaTime);

		// Set Matrices
		scm::Mat4 model = scm::Translate(0.0f, 0.0f, -3.0f) * scm::Scale(0.5f, 0.5f, 0.5f);
		shader.SetMat4("model", model);
		shader.SetMat4("view", editorCamera.GetView());
		shader.SetMat4("proj", editorCamera.GetProjection());
		shader.SetVec3("objectColor", scm::Vec3{ 1.0f, 0.5f, 0.2f });

		// Draw cube
		cube.Draw();

		// Swap buffers
		mainWindow.SwapBuffers();
	}

	return 0;
}