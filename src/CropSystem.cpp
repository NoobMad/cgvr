#include "CropSystem.h"
#include <GL/glut.h>
#include <cmath>
#include <algorithm>

CropSystem::CropSystem() {
    avgSunlight = 1.0f;
    shadedPercent = 0.0f;
    cropHealthScore = 100.0f;
    heatmapMode = false;

    // Field boundaries (covers the entire solar array footprint with farming margin)
    initGrid(-14.0f, 14.0f, -16.0f, 16.0f, 28, 28);
}

void CropSystem::reset() {
    for (auto& cell : grid) {
        cell.sunlightFraction = 1.0f;
        cell.dailyAccumulation = 0.0f;
        cell.isShaded = false;
    }
    avgSunlight = 1.0f;
    shadedPercent = 0.0f;
    cropHealthScore = 100.0f;
}

void CropSystem::initGrid(float fieldMinX, float fieldMaxX, float fieldMinZ, float fieldMaxZ, int resX, int resZ) {
    minX = fieldMinX;
    maxX = fieldMaxX;
    minZ = fieldMinZ;
    maxZ = fieldMaxZ;
    resolutionX = resX;
    resolutionZ = resZ;

    cellSizeX = (maxX - minX) / (float)resolutionX;
    cellSizeZ = (maxZ - minZ) / (float)resolutionZ;

    grid.clear();
    grid.resize(resolutionX * resolutionZ);

    for (int iz = 0; iz < resolutionZ; ++iz) {
        float cz = minZ + (iz + 0.5f) * cellSizeZ;
        for (int ix = 0; ix < resolutionX; ++ix) {
            float cx = minX + (ix + 0.5f) * cellSizeX;
            int idx = iz * resolutionX + ix;

            grid[idx].x = cx;
            grid[idx].z = cz;
            grid[idx].sunlightFraction = 1.0f;
            grid[idx].dailyAccumulation = 0.0f;
            grid[idx].isShaded = false;
        }
    }
}

// Ray-Quad analytical intersection test
bool CropSystem::checkRayQuadIntersection(const float rayOrigin[3], const float rayDir[3], const PanelQuad& quad) {
    float denom = quad.normal[0] * rayDir[0] +
                  quad.normal[1] * rayDir[1] +
                  quad.normal[2] * rayDir[2];

    // If ray is almost parallel or pointing away from panel front
    if (fabsf(denom) < 1e-4f) {
        return false;
    }

    // Vector from ray origin to quad vertex v0
    float v0_to_orig[3] = {
        quad.v0[0] - rayOrigin[0],
        quad.v0[1] - rayOrigin[1],
        quad.v0[2] - rayOrigin[2]
    };

    float t = (v0_to_orig[0] * quad.normal[0] +
               v0_to_orig[1] * quad.normal[1] +
               v0_to_orig[2] * quad.normal[2]) / denom;

    if (t < 0.1f) {
        return false; // Intersection behind ray origin or too close
    }

    // Intersection point P
    float hitPoint[3] = {
        rayOrigin[0] + t * rayDir[0],
        rayOrigin[1] + t * rayDir[1],
        rayOrigin[2] + t * rayDir[2]
    };

    // Vector cross-product test for convex quadrilateral:
    // P is inside quad v0-v1-v2-v3 if it is on the same side of each edge
    const float* verts[4] = { quad.v0, quad.v1, quad.v2, quad.v3 };
    for (int i = 0; i < 4; ++i) {
        const float* va = verts[i];
        const float* vb = verts[(i + 1) % 4];

        float edge[3] = { vb[0] - va[0], vb[1] - va[1], vb[2] - va[2] };
        float toHit[3] = { hitPoint[0] - va[0], hitPoint[1] - va[1], hitPoint[2] - va[2] };

        float cross[3] = {
            edge[1] * toHit[2] - edge[2] * toHit[1],
            edge[2] * toHit[0] - edge[0] * toHit[2],
            edge[0] * toHit[1] - edge[1] * toHit[0]
        };

        float dotNormal = cross[0] * quad.normal[0] +
                          cross[1] * quad.normal[1] +
                          cross[2] * quad.normal[2];

        if (dotNormal < -0.01f) {
            return false; // Outside edge
        }
    }

    return true; // Point is inside the solar panel quad
}

void CropSystem::updateSunlight(const float sunDir[3], const std::vector<PanelQuad>& panels, bool isSunUp) {
    if (!isSunUp || sunDir[1] <= 0.01f) {
        for (auto& cell : grid) {
            cell.sunlightFraction = 0.05f; // Night/twilight
            cell.isShaded = false;
        }
        avgSunlight = 0.05f;
        shadedPercent = 0.0f;
        return;
    }

    int totalShaded = 0;
    float sumLight = 0.0f;

    for (auto& cell : grid) {
        float samplePos[3] = { cell.x, 0.25f, cell.z }; // Raised slightly above ground
        bool occluded = false;

        for (const auto& quad : panels) {
            if (checkRayQuadIntersection(samplePos, sunDir, quad)) {
                occluded = true;
                break;
            }
        }

        cell.isShaded = occluded;
        if (occluded) {
            cell.sunlightFraction = 0.25f; // 25% diffuse skylight under PV canopy
            totalShaded++;
        } else {
            cell.sunlightFraction = 1.0f;  // 100% full direct sunlight
        }

        cell.dailyAccumulation += cell.sunlightFraction * 0.01f;
        sumLight += cell.sunlightFraction;
    }

    int numCells = (int)grid.size();
    if (numCells > 0) {
        avgSunlight = (sumLight / (float)numCells);
        shadedPercent = ((float)totalShaded / (float)numCells) * 100.0f;
    } else {
        avgSunlight = 1.0f;
        shadedPercent = 0.0f;
    }

    // Agrivoltaic crop health index (shade-tolerant horticulture/vegetables peak around 65-85% light)
    // Excessive shade (<30%) reduces health, moderate dappled shade prevents scorching
    if (avgSunlight >= 0.65f) {
        cropHealthScore = 95.0f + 5.0f * (avgSunlight - 0.65f) / 0.35f;
    } else if (avgSunlight >= 0.35f) {
        cropHealthScore = 70.0f + 25.0f * (avgSunlight - 0.35f) / 0.30f;
    } else {
        cropHealthScore = std::max(20.0f, 70.0f * (avgSunlight / 0.35f));
    }
}

void CropSystem::render(bool showHeatmap) {
    heatmapMode = showHeatmap;

    // 1. Render agricultural furrow beds / ground patches
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    float halfX = cellSizeX * 0.48f;
    float halfZ = cellSizeZ * 0.48f;

    for (const auto& cell : grid) {
        if (heatmapMode) {
            // Distinct Color Heatmap:
            // Green (>0.75) -> Yellow-Green (0.5-0.75) -> Orange (0.25-0.5) -> Red (<0.25)
            float r, g, b;
            if (cell.sunlightFraction >= 0.85f) {
                r = 0.15f; g = 0.82f; b = 0.18f; // Vibrant Green (Optimal)
            } else if (cell.sunlightFraction >= 0.50f) {
                r = 0.72f; g = 0.85f; b = 0.10f; // Sunlit Yellow-Green (Moderate)
            } else if (cell.sunlightFraction >= 0.26f) {
                r = 0.95f; g = 0.55f; b = 0.10f; // Amber/Orange (Reduced)
            } else {
                r = 0.85f; g = 0.18f; b = 0.12f; // Red/Brown (Severe shade)
            }

            GLfloat patchDiffuse[] = { r, g, b, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, patchDiffuse);
        } else {
            // Natural rich agricultural soil bed
            GLfloat soilDiffuse[] = { 0.32f, 0.22f, 0.14f, 1.0f };
            glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, soilDiffuse);
        }

        glBegin(GL_QUADS);
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(cell.x - halfX, 0.02f, cell.z - halfZ);
        glVertex3f(cell.x + halfX, 0.02f, cell.z - halfZ);
        glVertex3f(cell.x + halfX, 0.02f, cell.z + halfZ);
        glVertex3f(cell.x - halfX, 0.02f, cell.z + halfZ);
        glEnd();
    }
    glDisable(GL_POLYGON_OFFSET_FILL);

    // 2. Render individual 3D crop plants (corn stalks and leafy vegetation)
    // Only sample every alternate cell for high framerates while maintaining lush visual density
    for (size_t i = 0; i < grid.size(); i += 2) {
        const auto& cell = grid[i];
        renderPlant(cell.x, 0.02f, cell.z, cell.sunlightFraction, heatmapMode);
    }
}

void CropSystem::renderPlant(float px, float py, float pz, float lightLevel, bool heatmap) {
    glPushMatrix();
    glTranslatef(px, py, pz);

    // Set plant material
    GLfloat plantDiffuse[4];
    if (heatmap) {
        if (lightLevel >= 0.85f) {
            plantDiffuse[0] = 0.10f; plantDiffuse[1] = 0.85f; plantDiffuse[2] = 0.15f; plantDiffuse[3] = 1.0f;
        } else if (lightLevel >= 0.50f) {
            plantDiffuse[0] = 0.70f; plantDiffuse[1] = 0.85f; plantDiffuse[2] = 0.10f; plantDiffuse[3] = 1.0f;
        } else if (lightLevel >= 0.26f) {
            plantDiffuse[0] = 0.95f; plantDiffuse[1] = 0.50f; plantDiffuse[2] = 0.10f; plantDiffuse[3] = 1.0f;
        } else {
            plantDiffuse[0] = 0.80f; plantDiffuse[1] = 0.20f; plantDiffuse[2] = 0.10f; plantDiffuse[3] = 1.0f;
        }
    } else {
        // Natural lush green scaled by light reception
        float greenFactor = 0.45f + 0.55f * lightLevel;
        plantDiffuse[0] = 0.12f * greenFactor;
        plantDiffuse[1] = 0.65f * greenFactor;
        plantDiffuse[2] = 0.16f * greenFactor;
        plantDiffuse[3] = 1.0f;
    }

    GLfloat plantSpec[] = { 0.15f, 0.35f, 0.15f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, plantDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, plantSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 16.0f);

    // Plant Central Stalk (Cylinder / Box primitive)
    float stalkHeight = 0.65f * (0.6f + 0.4f * lightLevel);
    glPushMatrix();
    glTranslatef(0.0f, stalkHeight * 0.5f, 0.0f);
    glScalef(0.05f, stalkHeight, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Foliage Discs / Angled Leaves
    for (int angle = 0; angle < 360; angle += 120) {
        glPushMatrix();
        glRotatef((float)angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.18f, stalkHeight * 0.6f, 0.0f);
        glRotatef(35.0f, 0.0f, 0.0f, 1.0f);
        glScalef(0.24f, 0.03f, 0.10f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    glPopMatrix();
}
