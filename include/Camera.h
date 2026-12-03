#ifndef CAMERA_H
#define CAMERA_H

#include <GL/glut.h>
#include <cmath>

enum CameraMode {
    CAM_ORBIT = 0,
    CAM_FIRST_PERSON = 1,
    CAM_TOP_DOWN = 2
};

class Camera {
public:
    Camera();

    void reset();
    void setMode(CameraMode mode);
    CameraMode getMode() const { return currentMode; }

    // Transformation
    void applyView();

    // Mouse Controls
    void onMouseDown(int button, int state, int x, int y);
    void onMouseMove(int x, int y);
    void onMouseWheel(int button, int dir, int x, int y);

    // Keyboard Controls
    void moveForward(float delta);
    void moveRight(float delta);
    void moveUp(float delta);

    // Getters
    float getPosX() const { return posX; }
    float getPosY() const { return posY; }
    float getPosZ() const { return posZ; }

private:
    CameraMode currentMode;

    // Orbit Camera Parameters
    float orbitDistance;
    float orbitPitch;   // Degrees
    float orbitYaw;     // Degrees
    float targetX, targetY, targetZ;

    // First-person / Free Camera Parameters
    float posX, posY, posZ;
    float lookPitch, lookYaw;

    // Mouse drag state
    int lastMouseX, lastMouseY;
    bool isLeftDragging;
    bool isRightDragging;

    void updatePositionFromOrbit();
};

#endif // CAMERA_H
