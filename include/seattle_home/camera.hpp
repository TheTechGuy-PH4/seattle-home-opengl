#pragma once
#include <algorithm>
#include <cmath>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

namespace seattle_home {
// New implementation: the original externally referenced camera header was absent.
class Camera {
public:
    glm::vec3 position{0, 2, 6};
    float yaw = -90.0f;
    float pitch = 0.0f;
    float fov = 45.0f;
    glm::vec3 forward() const {
        const auto y = glm::radians(yaw), p = glm::radians(pitch);
        return glm::normalize(glm::vec3(std::cos(y)*std::cos(p), std::sin(p), std::sin(y)*std::cos(p)));
    }
    glm::mat4 view() const { return glm::lookAt(position, position + forward(), glm::vec3(0,1,0)); }
    void look_at(const glm::vec3& target) {
        const auto direction = glm::normalize(target-position);
        pitch = glm::degrees(std::asin(direction.y));
        yaw = glm::degrees(std::atan2(direction.z, direction.x));
    }
    void turn(float dx, float dy) {
        yaw += dx * 0.1f;
        pitch = std::clamp(pitch + dy * 0.1f, -89.0f, 89.0f);
    }
    void zoom(float dy) { fov = std::clamp(fov - dy, 15.0f, 75.0f); }
    void move(float forward_amount, float right_amount, float up_amount) {
        position += forward()*forward_amount
                  + glm::normalize(glm::cross(forward(),glm::vec3(0,1,0)))*right_amount
                  + glm::vec3(0,up_amount,0);
    }
};
inline glm::mat4 projection(const Camera& camera, int width, int height, bool orthographic) {
    const float aspect = static_cast<float>(width) / static_cast<float>(std::max(height,1));
    if (orthographic) return glm::ortho(-4.0f*aspect,4.0f*aspect,-4.0f,4.0f,0.1f,100.0f);
    return glm::perspective(glm::radians(camera.fov),aspect,0.1f,100.0f);
}
} // namespace seattle_home
