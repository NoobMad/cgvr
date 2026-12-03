#include "SunLight.h"
#include <GL/glu.h>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SunLight::SunLight() {
    timeOfDay = 12.0f; // Start at solar noon
    isPlaying = true;
    timeSpeed = 0.5f;  // 0.5 simulated hours per real second (24 sec per daytime)
    orbitRadius = 140.0f;

    calculateSunPosition();
    updateLightColors();
}

void SunLight::setTimeOfDay(float hours) {
    timeOfDay = std::max(6.0f, std::min(18.0f, hours));
    calculateSunPosition();
    updateLightColors();
}

void SunLight::update(float deltaTime) {
    if (isPlaying) {
        timeOfDay += timeSpeed * deltaTime;
        if (timeOfDay > 18.0f) {
            timeOfDay = 6.0f; // Loop day cycle
        }
        calculateSunPosition();
        updateLightColors();
    }
}

void SunLight::calculateSunPosition() {
    // Normalizing daylight from 6.0 to 18.0 to angle 0 to PI
    float dayProgress = (timeOfDay - 6.0f) / 12.0f;
    float sunAngleRad = dayProgress * (float)M_PI;

    // Seasonal/latitude culmination max elevation = 70 degrees
    float maxElevationRad = 70.0f * (float)M_PI / 180.0f;

    // Path: East (+X) at 6:00 -> South (+Z) at 12:00 -> West (-X) at 18:00
    sunX = orbitRadius * cosf(sunAngleRad);
    sunY = orbitRadius * sinf(sunAngleRad) * sinf(maxElevationRad);
    sunZ = orbitRadius * sinf(sunAngleRad) * cosf(maxElevationRad);

    // Calculate actual elevation in degrees
    float groundDist = sqrtf(sunX * sunX + sunZ * sunZ);
    elevationAngle = atan2f(sunY, groundDist) * 180.0f / (float)M_PI;
    azimuthAngle = atan2f(sunX, sunZ) * 180.0f / (float)M_PI;

    // Solar intensity peaks near noon (sin curve)
    solarIntensity = std::max(0.05f, sinf(sunAngleRad));
}

void SunLight::updateLightColors() {
    float dayProgress = (timeOfDay - 6.0f) / 12.0f;
    float noonWeight = sinf(dayProgress * (float)M_PI);

    // Morning/evening golden hour tint vs midday clean white
    diffuseColor[0] = 1.0f;
    diffuseColor[1] = 0.45f + 0.53f * noonWeight;
    diffuseColor[2] = 0.20f + 0.75f * noonWeight;
    diffuseColor[3] = 1.0f;

    // Scale diffuse by solar intensity
    diffuseColor[0] *= (0.4f + 0.6f * solarIntensity);
    diffuseColor[1] *= (0.4f + 0.6f * solarIntensity);
    diffuseColor[2] *= (0.4f + 0.6f * solarIntensity);

    // Ambient light - maintains soft baseline visibility
    ambientColor[0] = 0.20f + 0.22f * noonWeight;
    ambientColor[1] = 0.22f + 0.24f * noonWeight;
    ambientColor[2] = 0.25f + 0.25f * noonWeight;
    ambientColor[3] = 1.0f;

    // Specular highlight
    specularColor[0] = 0.8f * noonWeight + 0.2f;
    specularColor[1] = 0.8f * noonWeight + 0.2f;
    specularColor[2] = 0.7f * noonWeight + 0.2f;
    specularColor[3] = 1.0f;
}

void SunLight::applyLighting() {
    float lightPos[4] = { sunX, sunY, sunZ, 0.0f }; // Directional light from sun position

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientColor);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseColor);
    glLightfv(GL_LIGHT0, GL_SPECULAR, specularColor);
}

void SunLight::renderSun() {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);

    glPushMatrix();
    glTranslatef(sunX, sunY, sunZ);

    // Corona / outer glow (emissive disc / corona ring)
    float dayProgress = (timeOfDay - 6.0f) / 12.0f;
    float r = 1.0f;
    float g = 0.5f + 0.45f * sinf(dayProgress * (float)M_PI);
    float b = 0.2f + 0.70f * sinf(dayProgress * (float)M_PI);

    glColor4f(r, g, b, 0.4f);
    glutSolidSphere(10.0f, 20, 20);

    // Core bright sun sphere
    glColor3f(1.0f, 1.0f, 0.75f);
    glutSolidSphere(6.0f, 24, 24);

    glPopMatrix();
    glPopAttrib();
}

void SunLight::getLightPosition(float pos[4]) const {
    pos[0] = sunX;
    pos[1] = sunY;
    pos[2] = sunZ;
    pos[3] = 0.0f; // Directional
}

void SunLight::getSunDirection(float dir[3]) const {
    float len = sqrtf(sunX * sunX + sunY * sunY + sunZ * sunZ);
    if (len > 0.0001f) {
        dir[0] = sunX / len;
        dir[1] = sunY / len;
        dir[2] = sunZ / len;
    } else {
        dir[0] = 0.0f;
        dir[1] = 1.0f;
        dir[2] = 0.0f;
    }
}
