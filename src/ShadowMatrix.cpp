#include "ShadowMatrix.h"

void computeShadowMatrix(float shadowMat[16], const float lightPos[4], const float plane[4]) {
    // Dot product of plane and light position
    float dot = plane[0] * lightPos[0] +
                plane[1] * lightPos[1] +
                plane[2] * lightPos[2] +
                plane[3] * lightPos[3];

    // Column 0
    shadowMat[0]  = dot - lightPos[0] * plane[0];
    shadowMat[1]  = 0.0f - lightPos[1] * plane[0];
    shadowMat[2]  = 0.0f - lightPos[2] * plane[0];
    shadowMat[3]  = 0.0f - lightPos[3] * plane[0];

    // Column 1
    shadowMat[4]  = 0.0f - lightPos[0] * plane[1];
    shadowMat[5]  = dot - lightPos[1] * plane[1];
    shadowMat[6]  = 0.0f - lightPos[2] * plane[1];
    shadowMat[7]  = 0.0f - lightPos[3] * plane[1];

    // Column 2
    shadowMat[8]  = 0.0f - lightPos[0] * plane[2];
    shadowMat[9]  = 0.0f - lightPos[1] * plane[2];
    shadowMat[10] = dot - lightPos[2] * plane[2];
    shadowMat[11] = 0.0f - lightPos[3] * plane[2];

    // Column 3
    shadowMat[12] = 0.0f - lightPos[0] * plane[3];
    shadowMat[13] = 0.0f - lightPos[1] * plane[3];
    shadowMat[14] = 0.0f - lightPos[2] * plane[3];
    shadowMat[15] = dot - lightPos[3] * plane[3];
}
