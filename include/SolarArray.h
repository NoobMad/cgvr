#ifndef SOLARARRAY_H
#define SOLARARRAY_H

#include <GL/glut.h>
#include <vector>
#include <cmath>

struct PanelQuad {
    float v0[3], v1[3], v2[3], v3[3];
    float normal[3];
};

class SolarArray {
public:
    SolarArray();

    void reset();

    // Configuration setters & getters
    void setHeight(float h);
    float getHeight() const { return height; }
    void adjustHeight(float delta);

    void setTiltAngle(float degrees);
    float getTiltAngle() const { return tiltAngle; }
    void adjustTiltAngle(float delta);

    void setRowSpacing(float spacing);
    float getRowSpacing() const { return rowSpacing; }
    void adjustRowSpacing(float delta);

    int getNumRows() const { return numRows; }
    int getPanelsPerRow() const { return panelsPerRow; }
    int getTotalPanels() const { return numRows * panelsPerRow; }

    void setVisible(bool visible) { isVisible = visible; }
    bool getVisible() const { return isVisible; }

    // Rendering
    void render(const float sunDir[3]);
    void renderShadowGeometry();

    // Panel quads for analytical shadow/ray testing
    const std::vector<PanelQuad>& getPanelQuads() const { return cachedQuads; }
    void getPanelNormal(float n[3]) const;

private:
    float height;       // Ground clearance to bottom edge (meters, e.g. 1.5m to 5.0m)
    float tiltAngle;    // Tilt in degrees (0 = horizontal, 30 = typical optimal, 60 = steep)
    float rowSpacing;   // Distance between consecutive rows in Z (meters, e.g. 3.5m to 12.0m)
    int numRows;
    int panelsPerRow;
    bool isVisible;

    float panelWidth;   // Length along X (e.g. 2.2m)
    float panelLength;  // Width along tilted slope (e.g. 1.6m)
    float startX, startZ;

    std::vector<PanelQuad> cachedQuads;

    void updatePanelQuads();
    void renderSingleRack(float cx, float cz, const float sunDir[3]);
    void renderSingleRackShadow(float cx, float cz);
};

#endif // SOLARARRAY_H
