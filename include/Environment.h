#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <GL/glut.h>

class Environment {
public:
    Environment();

    void renderTerrain();
    void renderIrrigationCanal();
    void renderAgriculturalStructures();
    void renderPerimeterFence();
    void renderSkyDome(float timeOfDay, const float sunPos[4]);

private:
    void renderBarn(float x, float y, float z, float rotY);
    void renderSilo(float x, float y, float z);
    void renderTree(float x, float y, float z, float scale);
    void renderFenceSegment(float x1, float z1, float x2, float z2);
};

#endif // ENVIRONMENT_H
