#ifndef SUNLIGHT_H
#define SUNLIGHT_H

#include <GL/glut.h>
#include <cmath>

class SunLight {
public:
    SunLight();

    void update(float deltaTime);
    void applyLighting();
    void renderSun();

    // Time controls
    void setTimeOfDay(float hours); // 6.0f to 18.0f
    float getTimeOfDay() const { return timeOfDay; }
    void togglePlayPause() { isPlaying = !isPlaying; }
    bool getIsPlaying() const { return isPlaying; }
    void setTimeSpeed(float speed) { timeSpeed = speed; }
    float getTimeSpeed() const { return timeSpeed; }

    // Position and light vectors
    void getLightPosition(float pos[4]) const;
    void getSunDirection(float dir[3]) const;
    float getElevationAngle() const { return elevationAngle; }
    float getAzimuthAngle() const { return azimuthAngle; }

    // Solar intensity
    float getSolarIntensity() const { return solarIntensity; }

private:
    float timeOfDay;      // Hours: 6.0 to 18.0
    bool isPlaying;
    float timeSpeed;      // Hours per real second

    float elevationAngle; // Degrees
    float azimuthAngle;   // Degrees
    float sunX, sunY, sunZ;
    float orbitRadius;
    float solarIntensity; // 0.0 to 1.0 based on elevation

    float ambientColor[4];
    float diffuseColor[4];
    float specularColor[4];
    float skyColor[3];

    void calculateSunPosition();
    void updateLightColors();
};

#endif // SUNLIGHT_H
