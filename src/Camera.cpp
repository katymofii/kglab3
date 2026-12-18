#include "Camera.h"
#include <algorithm>
#include <cmath>

static float toRadians(float deg) {
    return deg * 3.1415926535f / 180.0f;
}

Camera::Camera(Vec3 startPos)
    : position(startPos),
      worldUp(0.0f, 1.0f, 0.0f),
      yaw(-90.0f),
      pitch(-22.0f),
      speed(14.0f),
      sensitivity(0.12f),
      fovDeg(45.0f) {
    updateVectors();
}

Mat4 Camera::getViewMatrix() const {
    return Mat4::lookAt(position, position + front, up);
}

void Camera::processKeyboard(CameraMove dir, float dt) {
    float v = speed * dt;
    if (dir == CameraMove::Forward)  position = position + front * v;
    if (dir == CameraMove::Backward) position = position - front * v;
    if (dir == CameraMove::Right)    position = position + right * v;
    if (dir == CameraMove::Left)     position = position - right * v;
    if (dir == CameraMove::Up)       position = position + worldUp * v;
    if (dir == CameraMove::Down)     position = position - worldUp * v;
}

void Camera::processMouse(float xOffset, float yOffset) {
    yaw += xOffset * sensitivity;
    pitch += yOffset * sensitivity;
    pitch = std::clamp(pitch, -89.0f, 89.0f);
    updateVectors();
}

void Camera::processScroll(float yOffset) {
    fovDeg -= yOffset * 2.0f;
    fovDeg = std::clamp(fovDeg, 20.0f, 80.0f);
}

void Camera::updateVectors() {
    Vec3 f;
    f.x = std::cos(toRadians(yaw)) * std::cos(toRadians(pitch));
    f.y = std::sin(toRadians(pitch));
    f.z = std::sin(toRadians(yaw)) * std::cos(toRadians(pitch));
    front = f.normalized();
    right = Vec3::cross(front, worldUp).normalized();
    up = Vec3::cross(right, front).normalized();
}
