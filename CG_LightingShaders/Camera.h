#pragma once
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    glm::vec3 position;
    float yaw;                 // наляво-надясно, в градуси
    float pitch;               // нагоре-надолу, в градуси
    float speed = 3.0f;        // единици в секунда
    float sensitivity = 0.1f;  // градуса на пиксел движение на мишката

    Camera(glm::vec3 startPos, float startYaw, float startPitch)
        : position(startPos), yaw(startYaw), pitch(startPitch) {
    }

    glm::vec3 front() const
    {
        glm::vec3 f;
        f.x = std::cos(glm::radians(yaw)) * std::cos(glm::radians(pitch));
        f.y = std::sin(glm::radians(pitch));
        f.z = std::sin(glm::radians(yaw)) * std::cos(glm::radians(pitch));
        return glm::normalize(f);
    }

    glm::mat4 viewMatrix() const
    {
        return glm::lookAt(position, position + front(), glm::vec3(0.0f, 1.0f, 0.0f));
    }

    void move(float forward, float right, float up, float dt)
    {
        glm::vec3 f = front();
        glm::vec3 r = glm::normalize(glm::cross(f, glm::vec3(0.0f, 1.0f, 0.0f)));
        position += (f * forward + r * right + glm::vec3(0.0f, 1.0f, 0.0f) * up) * speed * dt;
    }

    void rotate(float dx, float dy)
    {
        yaw += dx * sensitivity;
        pitch -= dy * sensitivity;
        if (pitch > 89.0f) pitch = 89.0f;   // да не се преобърне камерата
        if (pitch < -89.0f) pitch = -89.0f;
    }
};