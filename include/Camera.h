#pragma once

#include "Math3D.h"

enum class CameraMove {
    Forward,
    Backward,
    Left,
    Right,
    Up,
    Down
};

class Camera {
public:
    Vec3 position;
    Vec3 front;
    Vec3 up;
    Vec3 right;
    Vec3 worldUp;

    float yaw;
    float pitch;
    float speed;
    float sensitivity;
    float fovDeg;

    Camera(Vec3 startPos = Vec3(0.0f, 12.0f, 28.0f));

    Mat4 getViewMatrix() const;
    void processKeyboard(CameraMove dir, float dt);
    void processMouse(float xOffset, float yOffset);
    void processScroll(float yOffset);

private:
    void updateVectors();
};
