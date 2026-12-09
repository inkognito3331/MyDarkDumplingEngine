#pragma once
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace MyEngine {

	class Camera {
	public:
		glm::vec3 position;
		glm::vec3 front;
		glm::vec3 up;
		glm::vec3 right;
		glm::vec3 worldUp;

		float yaw;
		float pitch;
		float speed;
		float sensitivity;

		float fov;
		float aspect;
		float nearPlane;
		float farPlane;

		Camera(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 3.0f))
			: position(pos),
			worldUp(glm::vec3(0.0f, 1.0f, 0.0f)),
			front(glm::vec3(0.0f, 0.0f, -1.0f)),
			yaw(-90.0f),
			pitch(0.0f),
			speed(3.0f),
			sensitivity(0.1f),
			fov(45.0f),
			aspect(16.0f / 9.0f),
			nearPlane(0.1f),
			farPlane(100.0f)

		{
			updateVectors();
		}

		glm::mat4 getViewMatrix() const {
			return glm::lookAt(position, position + front, up);
		}

		glm::mat4 getProjectionMatrix() const {
			return glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
		}

		void processKeyboard(int direction, float deltaTime) {
			float velocity = speed * deltaTime;
			if (direction == 0) position += front * velocity;
			if (direction == 1) position -= front * velocity;
			if (direction == 2) position -= right * velocity;
			if (direction == 3) position += right * velocity;
		}

		void processMouse(float xoffset, float yoffset) {
			xoffset *= sensitivity;
			yoffset *= sensitivity;
			yaw += xoffset;
			pitch += yoffset;

			if (pitch > 89.0f) pitch = 89.0f;
			if (pitch < -89.0f) pitch = -89.0f;

			updateVectors();

		}

	private:
		void updateVectors() {
			glm::vec3 f;
			f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
			f.y = sin(glm::radians(pitch));
			f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
			front = glm::normalize(f);
			right = glm::normalize(glm::cross(front, worldUp));
			up = glm::normalize(glm::cross(right, front));
		}

	};
} // namespace MyEngine