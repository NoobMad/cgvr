#ifndef CROPSYSTEM_H
#define CROPSYSTEM_H

#include <GL/glut.h>
#include <vector>
#include "SolarArray.h"

struct CropCell {
    float x, z;
    float sunlightFraction;  // Instantaneous: 1.0 = direct sun, 0.25 = diffuse/shaded
    float dailyAccumulation; // Cumulative light received today
    bool isShaded;
};

class CropSystem {
public:
    CropSystem();

    void reset();

    // Field configuration
    void initGrid(float fieldMinX, float fieldMaxX, float fieldMinZ, float fieldMaxZ, int resX = 36, int resZ = 36);

    // Update sunlight calculations given sun direction and panels
    void updateSunlight(const float sunDir[3], const std::vector<PanelQuad>& panels, bool isSunUp);

    // Rendering
    void render(bool showHeatmap);

    // Metrics
    float getAverageSunlight() const { return avgSunlight; }
    float getShadedPercentage() const { return shadedPercent; }
    float getCropHealthScore() const { return cropHealthScore; }

    void setHeatmapMode(bool enable) { heatmapMode = enable; }
    bool getHeatmapMode() const { return heatmapMode; }

private:
    int resolutionX;
    int resolutionZ;
    float minX, maxX, minZ, maxZ;
    float cellSizeX, cellSizeZ;

    std::vector<CropCell> grid;
    float avgSunlight;
    float shadedPercent;
    float cropHealthScore; // 0.0 to 100.0%
    bool heatmapMode;

    void renderPlant(float px, float py, float pz, float lightLevel, bool heatmap);
    bool checkRayQuadIntersection(const float rayOrigin[3], const float rayDir[3], const PanelQuad& quad);
};

#endif // CROPSYSTEM_H
