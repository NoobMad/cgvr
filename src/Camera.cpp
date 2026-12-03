#include "Camera.h"
#include <GL/glu.h>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Camera::Camera() {
    reset();
}

void Camera::reset() {
    currentMode = CAM_ORBIT;

    orbitDistance = 42.0f;
    orbitPitch = 28.0f;   // Looking slightly down
    orbitYaw = 40.0f;     // Isometric agricultural angle
    targetX = 0.0f;
    targetY = 2.0f;
    targetZ = 0.0f;

    posX = 0.0f;
    posY = 2.0f;
    posZ = 30.0f;
    lookPitch = 0.0f;
    lookYaw = 0.0f;

    lastMouseX = 0;
    lastMouseY = 0;
    isLeftDragging = false;
    isRightDragging = false;

    updatePositionFromOrbit();
}

void Camera::setMode(CameraMode mode) {
    currentMode = mode;
    if (currentMode == CAM_TOP_DOWN) {
        orbitPitch = 89.0f;
        orbitYaw = 0.0f;
        orbitDistance = 55.0f;
        targetX = 0.0f;
        targetY = 0.0f;
        targetZ = 0.0f;
        updatePositionFromOrbit();
    } else if (currentMode == CAM_ORBIT) {
        orbitDistance = 42.0f;
        orbitPitch = 28.0f;
        orbitYaw = 40.0f;
        updatePositionFromOrbit();
    }
}

void Camera::updatePositionFromOrbit() {
    float radPitch = orbitPitch * (float)M_PI / 180.0f;
    float radYaw = orbitYaw * (float)M_PI / 180.0f;

    posX = targetX + orbitDistance * cosf(radPitch) * sinf(radYaw);
    posY = targetY + orbitDistance * sinf(radPitch);
    posZ = targetZ + orbitDistance * cosf(radPitch) * cosf(radYaw);
}

void Camera::applyView() {
    if (currentMode == CAM_ORBIT) {
        updatePositionFromOrbit();
        gluLookAt(posX, posY, posZ,
                  targetX, targetY, targetZ,
                  0.0f, 1.0f, 0.0f);
    } else if (currentMode == CAM_TOP_DOWN) {
        gluLookAt(targetX, orbitDistance, targetZ,
                  targetX, 0.0f, targetZ,
                  0.0f, 0.0f, -1.0f);
    } else { // CAM_FIRST_PERSON
        float radPitch = lookPitch * (float)M_PI / 180.0f;
        float radYaw = lookYaw * (float)M_PI / 180.0f;

        float forwardX = cosf(radPitch) * sinf(radYaw);
        float forwardY = sinf(radPitch);
        float forwardZ = -cosf(radPitch) * cosf(radYaw);

        gluLookAt(posX, posY, posZ,
                  posX + forwardX, posY + forwardY, posZ + forwardZ,
                  0.0f, 1.0f, 0.0f);
    }
}

void Camera::onMouseDown(int button, int state, int x, int y) {
    lastMouseX = x;
    lastMouseY = y;

    if (button == GLUT_LEFT_BUTTON) {
        isLeftDragging = (state == GLUT_DOWN);
    } else if (button == GLUT_RIGHT_BUTTON) {
        isRightDragging = (state == GLUT_DOWN);
    }
}

void Camera::onMouseMove(int x, int y) {
    int dx = x - lastMouseX;
    int dy = y - lastMouseY;
    lastMouseX = x;
    lastMouseY = y;

    if (currentMode == CAM_ORBIT || currentMode == CAM_TOP_DOWN) {
        if (isLeftDragging) {
            orbitYaw += dx * 0.4f;
            orbitPitch += dy * 0.4f;

            if (orbitPitch > 89.0f) orbitPitch = 89.0f;
            if (orbitPitch < 5.0f) orbitPitch = 5.0f;

            updatePositionFromOrbit();
        } else if (isRightDragging) {
            orbitDistance += dy * 0.15f;
            if (orbitDistance < 5.0f) orbitDistance = 5.0f;
            if (orbitDistance > 120.0f) orbitDistance = 120.0f;
            updatePositionFromOrbit();
        }
    } else { // First Person
        if (isLeftDragging || isRightDragging) {
            lookYaw += dx * 0.3f;
            lookPitch -= dy * 0.3f;

            if (lookPitch > 85.0f) lookPitch = 85.0f;
            if (lookPitch < -85.0f) lookPitch = -85.0f;
        }
    }
}

void Camera::onMouseWheel(int button, int dir, int x, int y) {
    (void)button; (void)x; (void)y;
    if (dir > 0) {
        orbitDistance = std::max(5.0f, orbitDistance - 2.5f);
    } else {
        orbitDistance = std::min(120.0f, orbitDistance + 2.5f);
    }
    updatePositionFromOrbit();
}

void Camera::moveForward(float delta) {
    if (currentMode == CAM_FIRST_PERSON) {
        float radYaw = lookYaw * (float)M_PI / 180.0f;
        posX += sinf(radYaw) * delta;
        posZ -= cosf(radYaw) * delta;
    } else {
        orbitDistance = std::max(5.0f, std::min(120.0f, orbitDistance - delta));
        updatePositionFromOrbit();
    }
}

void Camera::moveRight(float delta) {
    if (currentMode == CAM_FIRST_PERSON) {
        float radYaw = lookYaw * (float)M_PI / 180.0f;
        posX += cosf(radYaw) * delta;
        posZ += sinf(radYaw) * delta;
    } else {
        targetX += delta * 0.5f;
        updatePositionFromOrbit();
    }
}

void Camera::moveUp(float delta) {
    if (currentMode == CAM_FIRST_PERSON) {
        posY = std::max(0.5f, posY + delta);
    } else {
        targetY = std::max(0.0f, targetY + delta);
        updatePositionFromOrbit();
    }
}
