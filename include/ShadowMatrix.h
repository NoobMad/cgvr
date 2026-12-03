#ifndef SHADOWMATRIX_H
#define SHADOWMATRIX_H

// Computes the 4x4 Blinn planar shadow projection matrix onto a plane:
// Plane equation: plane[0]*x + plane[1]*y + plane[2]*z + plane[3] = 0
// lightPos[4]: (x, y, z, w)
void computeShadowMatrix(float shadowMat[16], const float lightPos[4], const float plane[4]);

#endif // SHADOWMATRIX_H
