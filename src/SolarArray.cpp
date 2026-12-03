#include "SolarArray.h"
#include <GL/glut.h>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SolarArray::SolarArray() {
    reset();
}

void SolarArray::reset() {
    height = 3.2f;        // 3.2m elevated clearance for agrivoltaics
    tiltAngle = 28.0f;    // 28 degrees optimal latitude tilt
    rowSpacing = 6.5f;    // 6.5m inter-row spacing for crop sunlight
    numRows = 4;
    panelsPerRow = 5;
    isVisible = true;

    panelWidth = 3.4f;    // 3.4m wide table (2 modules side by side)
    panelLength = 2.0f;   // 2.0m along tilt slope

    startX = -((panelsPerRow - 1) * (panelWidth + 0.6f)) * 0.5f;
    startZ = -((numRows - 1) * rowSpacing) * 0.5f;

    updatePanelQuads();
}

void SolarArray::setHeight(float h) {
    height = std::max(1.2f, std::min(5.5f, h));
    updatePanelQuads();
}

void SolarArray::adjustHeight(float delta) {
    setHeight(height + delta);
}

void SolarArray::setTiltAngle(float degrees) {
    tiltAngle = std::max(0.0f, std::min(65.0f, degrees));
    updatePanelQuads();
}

void SolarArray::adjustTiltAngle(float delta) {
    setTiltAngle(tiltAngle + delta);
}

void SolarArray::setRowSpacing(float spacing) {
    rowSpacing = std::max(2.8f, std::min(12.0f, spacing));
    updatePanelQuads();
}

void SolarArray::adjustRowSpacing(float delta) {
    setRowSpacing(rowSpacing + delta);
}

void SolarArray::getPanelNormal(float n[3]) const {
    float tiltRad = tiltAngle * (float)M_PI / 180.0f;
    // Facing South (+Z direction) tilted upwards (+Y)
    n[0] = 0.0f;
    n[1] = cosf(tiltRad);
    n[2] = sinf(tiltRad); // Positive Z is South
}

void SolarArray::updatePanelQuads() {
    cachedQuads.clear();
    if (!isVisible) return;

    startX = -((panelsPerRow - 1) * (panelWidth + 0.6f)) * 0.5f;
    startZ = -((numRows - 1) * rowSpacing) * 0.5f;

    float tiltRad = tiltAngle * (float)M_PI / 180.0f;
    float halfW = panelWidth * 0.5f;
    float halfL = panelLength * 0.5f;

    float dy = halfL * sinf(tiltRad);
    float dz = halfL * cosf(tiltRad);

    float norm[3];
    getPanelNormal(norm);

    for (int r = 0; r < numRows; ++r) {
        float cz = startZ + r * rowSpacing;
        for (int c = 0; c < panelsPerRow; ++c) {
            float cx = startX + c * (panelWidth + 0.6f);

            PanelQuad quad;
            quad.normal[0] = norm[0];
            quad.normal[1] = norm[1];
            quad.normal[2] = norm[2];

            // 4 corners of tilted rectangular panel
            // Top edge (higher Y, further South/North depending on tilt)
            quad.v0[0] = cx - halfW;
            quad.v0[1] = height + dy;
            quad.v0[2] = cz - dz;

            quad.v1[0] = cx + halfW;
            quad.v1[1] = height + dy;
            quad.v1[2] = cz - dz;

            // Bottom edge
            quad.v2[0] = cx + halfW;
            quad.v2[1] = height - dy;
            quad.v2[2] = cz + dz;

            quad.v3[0] = cx - halfW;
            quad.v3[1] = height - dy;
            quad.v3[2] = cz + dz;

            cachedQuads.push_back(quad);
        }
    }
}

void SolarArray::render(const float sunDir[3]) {
    if (!isVisible) return;

    startX = -((panelsPerRow - 1) * (panelWidth + 0.6f)) * 0.5f;
    startZ = -((numRows - 1) * rowSpacing) * 0.5f;

    for (int r = 0; r < numRows; ++r) {
        float cz = startZ + r * rowSpacing;
        for (int c = 0; c < panelsPerRow; ++c) {
            float cx = startX + c * (panelWidth + 0.6f);
            renderSingleRack(cx, cz, sunDir);
        }
    }
}

void SolarArray::renderSingleRack(float cx, float cz, const float sunDir[3]) {
    float halfW = panelWidth * 0.5f;
    float halfL = panelLength * 0.5f;
    float tiltRad = tiltAngle * (float)M_PI / 180.0f;
    float dy = halfL * sinf(tiltRad);
    float dz = halfL * cosf(tiltRad);

    // 1. Render Steel Mounting Stanchions (Dual vertical pillars)
    GLfloat stanchionColor[] = { 0.65f, 0.67f, 0.70f, 1.0f };
    GLfloat stanchionSpec[]  = { 0.50f, 0.50f, 0.50f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, stanchionColor);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, stanchionSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 32.0f);

    float postOffset = halfW * 0.65f;
    float pillarRadius = 0.08f;

    for (int p = -1; p <= 1; p += 2) {
        float px = cx + p * postOffset;
        glPushMatrix();
        glTranslatef(px, height * 0.5f, cz);
        glScalef(pillarRadius * 2.0f, height, pillarRadius * 2.0f);
        glutSolidCube(1.0);
        glPopMatrix();

        // Concrete footings at ground level
        glPushMatrix();
        glTranslatef(px, 0.15f, cz);
        GLfloat footingColor[] = { 0.50f, 0.50f, 0.52f, 1.0f };
        glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, footingColor);
        glScalef(0.40f, 0.30f, 0.40f);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // Horizontal steel torque beam connecting the two posts
    glPushMatrix();
    glTranslatef(cx, height, cz);
    glScalef(postOffset * 2.2f, 0.12f, 0.12f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, stanchionColor);
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. Solar PV Panel Surface
    // Check dot product with sun direction to visualize active sunlight reception
    float norm[3];
    getPanelNormal(norm);
    float sunDot = norm[0] * sunDir[0] + norm[1] * sunDir[1] + norm[2] * sunDir[2];

    // Color: Deep Blue when passive, energetic Yellowish-Gold sheen when facing sunlight directly
    GLfloat panelDiffuse[4];
    if (sunDot > 0.05f) {
        // Active solar absorption: blends from deep photovoltaic indigo to radiant sunlit gold/yellow
        float sunFactor = std::min(1.0f, sunDot * 1.3f);
        panelDiffuse[0] = 0.10f + 0.70f * sunFactor;  // Golden yellow component
        panelDiffuse[1] = 0.22f + 0.65f * sunFactor;
        panelDiffuse[2] = 0.60f - 0.35f * sunFactor;
        panelDiffuse[3] = 1.0f;
    } else {
        // In shadow / facing away
        panelDiffuse[0] = 0.08f;
        panelDiffuse[1] = 0.12f;
        panelDiffuse[2] = 0.28f;
        panelDiffuse[3] = 1.0f;
    }

    GLfloat panelSpec[] = { 0.8f, 0.8f, 0.9f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, panelDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, panelSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 64.0f);

    // Render panel quad
    glBegin(GL_QUADS);
    glNormal3fv(norm);
    glVertex3f(cx - halfW, height + dy, cz - dz);
    glVertex3f(cx + halfW, height + dy, cz - dz);
    glVertex3f(cx + halfW, height - dy, cz + dz);
    glVertex3f(cx - halfW, height - dy, cz + dz);
    glEnd();

    // 3. Aluminum frame outline & Silicon cell grid lines
    glPushAttrib(GL_LIGHTING_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(0.85f, 0.88f, 0.92f); // Metallic silver frame
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);
    glVertex3f(cx - halfW, height + dy + 0.01f, cz - dz);
    glVertex3f(cx + halfW, height + dy + 0.01f, cz - dz);
    glVertex3f(cx + halfW, height - dy + 0.01f, cz + dz);
    glVertex3f(cx - halfW, height - dy + 0.01f, cz + dz);
    glEnd();

    // Center divider between twin modules
    glBegin(GL_LINES);
    glVertex3f(cx, height + dy + 0.01f, cz - dz);
    glVertex3f(cx, height - dy + 0.01f, cz + dz);
    glEnd();

    glLineWidth(1.0f);
    glPopAttrib();
}

void SolarArray::renderShadowGeometry() {
    if (!isVisible) return;

    startX = -((panelsPerRow - 1) * (panelWidth + 0.6f)) * 0.5f;
    startZ = -((numRows - 1) * rowSpacing) * 0.5f;

    for (int r = 0; r < numRows; ++r) {
        float cz = startZ + r * rowSpacing;
        for (int c = 0; c < panelsPerRow; ++c) {
            float cx = startX + c * (panelWidth + 0.6f);
            renderSingleRackShadow(cx, cz);
        }
    }
}

void SolarArray::renderSingleRackShadow(float cx, float cz) {
    float halfW = panelWidth * 0.5f;
    float halfL = panelLength * 0.5f;
    float tiltRad = tiltAngle * (float)M_PI / 180.0f;
    float dy = halfL * sinf(tiltRad);
    float dz = halfL * cosf(tiltRad);

    // Panel quad shadow
    glBegin(GL_QUADS);
    glVertex3f(cx - halfW, height + dy, cz - dz);
    glVertex3f(cx + halfW, height + dy, cz - dz);
    glVertex3f(cx + halfW, height - dy, cz + dz);
    glVertex3f(cx - halfW, height - dy, cz + dz);
    glEnd();

    // Pillars shadow
    float postOffset = halfW * 0.65f;
    for (int p = -1; p <= 1; p += 2) {
        float px = cx + p * postOffset;
        glPushMatrix();
        glTranslatef(px, height * 0.5f, cz);
        glScalef(0.16f, height, 0.16f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
}
