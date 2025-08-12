#pragma once

#include <algorithm>

#include "SillyMath.h"
#include "Window.h"
#include "InputHandler.h"

namespace sc
{
	class Camera
	{
	public:
		scm::Vec3 pos;
		scm::Vec3 focus;
		scm::Vec3 tempUp;

	protected:
		float fieldOfView;
		float aspectRatio;
		float near;
		float far;
        scm::Mat4 viewMatrix;
        scm::Mat4 projMatrix;

	public:
		Camera(Window* window)
			: pos(0.0f, 0.0f, 3.0f), focus(0.0f, 0.0f, 0.0f), tempUp(0.0f, 1.0f, 0.0f), 
			fieldOfView(45.0f), aspectRatio(window->GetAspectRatio()), near(0.1f), far(100.0f)
		{
			CreateCamera();
		}

		Camera(Window* window, scm::Vec3 eye, scm::Vec3 center, scm::Vec3 up, float FOV, float n, float f)
			: pos(eye), focus(center), tempUp(up),
			fieldOfView(FOV), aspectRatio(window->GetAspectRatio()), near(n), far(f)
		{
			CreateCamera();
		}

		Camera CreateCamera()
		{
			// Create view matrix
		    viewMatrix = scm::LookAt(pos, focus, tempUp);

			// Create the projection matrix
			projMatrix = scm::Perspective(fieldOfView, aspectRatio, near, far);
		}

        scm::Mat4 GetView() { return viewMatrix; }
        scm::Mat4 GetProjection() { return projMatrix; }

		scm::Vec3 GetForward() { return scm::Normalize(focus - pos); }
		scm::Vec3 GetRight() { return scm::Normalize(scm::Cross(GetForward(), tempUp)); }
		scm::Vec3 GetUp() { return scm::Cross(GetRight(), GetForward()); }
	};

    class EditorCamera : public Camera
    {
    public:
        float Yaw = -90.f;
        float Pitch = 0.f;
        float MovementSpeed = 5.f;
        float MouseSensitivity = 0.1f;

        EditorCamera(Window* window) : Camera(window)
        {
            UpdateCameraVectors();
        }

        void UpdateFlyCamera(const InputHandler& input, GLFWwindow* glfwWin, float dt)
        {
            // Enable fly mode only if right mouse button is pressed
            if (input.IsMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT))
            {
                input.PrintDebug("Fly mode ACTIVATED");

                // Lock and hide cursor for better fly camera control
                glfwSetInputMode(glfwWin, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

                // Only process movement if we have valid mouse deltas
                if (!input.IsFirstMouse())
                {
                    // Mouse movement to update yaw and pitch
                    float dx = input.GetMouseDeltaX();
                    float dy = input.GetMouseDeltaY();

                    Yaw += dx * MouseSensitivity;
                    Pitch += dy * MouseSensitivity;

                    // Clamp pitch so camera doesn't flip upside down
                    Pitch = std::clamp(Pitch, -89.f, 89.f);

                    UpdateCameraVectors();

                    // Movement directions relative to camera orientation
                    scm::Vec3 forward = GetForward();
                    scm::Vec3 right = GetRight();
                    scm::Vec3 up = tempUp;

                    // WASD movement
                    if (input.IsKeyPressed(GLFW_KEY_W))
                        pos += forward * MovementSpeed * dt;
                    if (input.IsKeyPressed(GLFW_KEY_S))
                        pos -= forward * MovementSpeed * dt;
                    if (input.IsKeyPressed(GLFW_KEY_A))
                        pos -= right * MovementSpeed * dt;
                    if (input.IsKeyPressed(GLFW_KEY_D))
                        pos += right * MovementSpeed * dt;

                    // Q/E vertical movement
                    if (input.IsKeyPressed(GLFW_KEY_Q))
                        pos -= up * MovementSpeed * dt;
                    if (input.IsKeyPressed(GLFW_KEY_E))
                        pos += up * MovementSpeed * dt;

                    // Update view matrix
                    viewMatrix = scm::LookAt(pos, pos + forward, up);
                }
            }
            else
            {
                // Unlock and show cursor when not flying
                glfwSetInputMode(glfwWin, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            }
        }

    private:
        float DegreesToRadians(float deg) { return deg * PI / 180.f; }

        void UpdateCameraVectors()
        {
            // Calculate new front vector
            scm::Vec3 front;
            front.x() = cosf(DegreesToRadians(Yaw)) * cosf(DegreesToRadians(Pitch));
            front.y() = sinf(DegreesToRadians(Pitch));
            front.z() = sinf(DegreesToRadians(Yaw)) * cosf(DegreesToRadians(Pitch));

            // Update focus point
            focus = pos + scm::Normalize(front);

            // Recalculate right and up vectors
            scm::Vec3 right = scm::Normalize(scm::Cross(front, scm::Vec3(0.0f, 1.0f, 0.0f)));
            tempUp = scm::Normalize(scm::Cross(right, front));
        }
    };
}