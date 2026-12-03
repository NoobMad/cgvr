#include "Environment.h"
#include <GL/glu.h>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Environment::Environment() {}

void Environment::renderTerrain() {
    // 1. Broad Surrounding Landscape (Pasture Grass)
    GLfloat grassDiffuse[] = { 0.28f, 0.48f, 0.18f, 1.0f };
    GLfloat grassSpec[]    = { 0.05f, 0.05f, 0.05f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, grassDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, grassSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 4.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-80.0f, 0.0f, -80.0f);
    glVertex3f( 80.0f, 0.0f, -80.0f);
    glVertex3f( 80.0f, 0.0f,  80.0f);
    glVertex3f(-80.0f, 0.0f,  80.0f);
    glEnd();

    // 2. Central Agricultural Soil Plot
    GLfloat soilDiffuse[] = { 0.38f, 0.26f, 0.16f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, soilDiffuse);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-16.0f, 0.01f, -18.0f);
    glVertex3f( 16.0f, 0.01f, -18.0f);
    glVertex3f( 16.0f, 0.01f,  18.0f);
    glVertex3f(-16.0f, 0.01f,  18.0f);
    glEnd();

    // 3. Gravel Farm Pathways
    GLfloat pathDiffuse[] = { 0.58f, 0.55f, 0.48f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, pathDiffuse);

    // North-South tractor road
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(-19.5f, 0.015f, -35.0f);
    glVertex3f(-16.5f, 0.015f, -35.0f);
    glVertex3f(-16.5f, 0.015f,  35.0f);
    glVertex3f(-19.5f, 0.015f,  35.0f);
    glEnd();
}

void Environment::renderIrrigationCanal() {
    float canalX = 20.0f;
    float canalW = 2.4f;
    float canalHalfW = canalW * 0.5f;
    float length = 40.0f;

    // Concrete Canal Banks
    GLfloat bankColor[] = { 0.55f, 0.55f, 0.56f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, bankColor);

    // West bank
    glBegin(GL_QUADS);
    glNormal3f(-0.707f, 0.707f, 0.0f);
    glVertex3f(canalX - canalHalfW - 0.4f, 0.05f, -length);
    glVertex3f(canalX - canalHalfW, -0.35f, -length);
    glVertex3f(canalX - canalHalfW, -0.35f, length);
    glVertex3f(canalX - canalHalfW - 0.4f, 0.05f, length);
    glEnd();

    // East bank
    glBegin(GL_QUADS);
    glNormal3f(0.707f, 0.707f, 0.0f);
    glVertex3f(canalX + canalHalfW, -0.35f, -length);
    glVertex3f(canalX + canalHalfW + 0.4f, 0.05f, -length);
    glVertex3f(canalX + canalHalfW + 0.4f, 0.05f, length);
    glVertex3f(canalX + canalHalfW, -0.35f, length);
    glEnd();

    // Water Surface
    GLfloat waterDiffuse[] = { 0.12f, 0.48f, 0.85f, 0.85f };
    GLfloat waterSpec[]    = { 0.95f, 0.95f, 1.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, waterDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, waterSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 96.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glVertex3f(canalX - canalHalfW, -0.10f, -length);
    glVertex3f(canalX + canalHalfW, -0.10f, -length);
    glVertex3f(canalX + canalHalfW, -0.10f, length);
    glVertex3f(canalX - canalHalfW, -0.10f, length);
    glEnd();

    // Wooden Crossing Bridge
    GLfloat woodColor[] = { 0.48f, 0.32f, 0.18f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, woodColor);

    glPushMatrix();
    glTranslatef(canalX, 0.12f, 0.0f);
    glScalef(canalW + 1.2f, 0.15f, 2.5f);
    glutSolidCube(1.0);
    glPopMatrix();
}

void Environment::renderAgriculturalStructures() {
    // Red Agricultural Barn (North of field)
    renderBarn(-26.0f, 0.0f, -12.0f, 35.0f);

    // Grain Silo next to Barn
    renderSilo(-33.0f, 0.0f, -6.0f);

    // Decorative Farm Trees along perimeter
    renderTree(-25.0f, 0.0f,  18.0f, 1.1f);
    renderTree(-28.0f, 0.0f,  25.0f, 0.9f);
    renderTree( 26.0f, 0.0f, -22.0f, 1.2f);
    renderTree( 27.0f, 0.0f,  20.0f, 1.0f);
}

void Environment::renderBarn(float x, float y, float z, float rotY) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);

    // Main Barn Red Body
    GLfloat barnRed[] = { 0.72f, 0.18f, 0.14f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, barnRed);

    glPushMatrix();
    glTranslatef(0.0f, 2.5f, 0.0f);
    glScalef(6.0f, 5.0f, 9.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // White Trim Borders & Double Door
    GLfloat whiteTrim[] = { 0.92f, 0.92f, 0.94f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, whiteTrim);

    glPushMatrix();
    glTranslatef(0.0f, 1.8f, 4.52f);
    glScalef(2.4f, 3.2f, 0.05f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Sloped Barn Roof (Charcoal Shingles)
    GLfloat roofColor[] = { 0.22f, 0.24f, 0.28f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, roofColor);

    glBegin(GL_TRIANGLES);
    // Front gable
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(-3.2f, 5.0f, 4.6f);
    glVertex3f( 3.2f, 5.0f, 4.6f);
    glVertex3f( 0.0f, 7.2f, 4.6f);
    // Back gable
    glNormal3f(0.0f, 0.0f, -1.0f);
    glVertex3f(-3.2f, 5.0f, -4.6f);
    glVertex3f( 0.0f, 7.2f, -4.6f);
    glVertex3f( 3.2f, 5.0f, -4.6f);
    glEnd();

    // Roof slopes
    glBegin(GL_QUADS);
    // Right slope
    glNormal3f(0.6f, 0.8f, 0.0f);
    glVertex3f( 0.0f, 7.2f,  4.8f);
    glVertex3f( 3.4f, 4.8f,  4.8f);
    glVertex3f( 3.4f, 4.8f, -4.8f);
    glVertex3f( 0.0f, 7.2f, -4.8f);
    // Left slope
    glNormal3f(-0.6f, 0.8f, 0.0f);
    glVertex3f(-3.4f, 4.8f,  4.8f);
    glVertex3f( 0.0f, 7.2f,  4.8f);
    glVertex3f( 0.0f, 7.2f, -4.8f);
    glVertex3f(-3.4f, 4.8f, -4.8f);
    glEnd();

    glPopMatrix();
}

void Environment::renderSilo(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Silo Body (Corrugated Galvanized Metal)
    GLfloat metalDiffuse[] = { 0.68f, 0.70f, 0.74f, 1.0f };
    GLfloat metalSpec[]    = { 0.60f, 0.60f, 0.65f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, metalDiffuse);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, metalSpec);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 48.0f);

    float siloRadius = 1.8f;
    float siloHeight = 9.0f;
    int segments = 16;

    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * 2.0f * (float)M_PI / segments;
        float nx = cosf(angle);
        float nz = sinf(angle);
        glNormal3f(nx, 0.0f, nz);
        glVertex3f(nx * siloRadius, siloHeight, nz * siloRadius);
        glVertex3f(nx * siloRadius, 0.0f, nz * siloRadius);
    }
    glEnd();

    // Silo Dome Cap
    glPushMatrix();
    glTranslatef(0.0f, siloHeight, 0.0f);
    glutSolidSphere(siloRadius, 16, 16);
    glPopMatrix();

    glPopMatrix();
}

void Environment::renderTree(float x, float y, float z, float scale) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(scale, scale, scale);

    // Tree Trunk
    GLfloat trunkColor[] = { 0.42f, 0.28f, 0.16f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, trunkColor);

    glPushMatrix();
    glTranslatef(0.0f, 1.5f, 0.0f);
    glScalef(0.4f, 3.0f, 0.4f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Tree Foliage Canopies (Tiered green spheres)
    GLfloat foliageColor[] = { 0.18f, 0.52f, 0.16f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, foliageColor);

    glPushMatrix();
    glTranslatef(0.0f, 3.6f, 0.0f);
    glutSolidSphere(1.8f, 12, 12);
    glTranslatef(0.0f, 1.5f, 0.0f);
    glutSolidSphere(1.4f, 10, 10);
    glPopMatrix();

    glPopMatrix();
}

void Environment::renderPerimeterFence() {
    // Farm plot wooden fence boundary
    float fx1 = -16.5f, fx2 = 16.5f;
    float fz1 = -18.5f, fz2 = 18.5f;

    GLfloat postColor[] = { 0.52f, 0.40f, 0.28f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE, postColor);

    // Fence posts at corners and intervals
    for (float x = fx1; x <= fx2; x += 4.0f) {
        glPushMatrix();
        glTranslatef(x, 0.6f, fz1);
        glScalef(0.12f, 1.2f, 0.12f);
        glutSolidCube(1.0);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(x, 0.6f, fz2);
        glScalef(0.12f, 1.2f, 0.12f);
        glutSolidCube(1.0);
        glPopMatrix();
    }
}

void Environment::renderSkyDome(float timeOfDay, const float sunPos[4]) {
    (void)sunPos;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDepthMask(GL_FALSE); // Don't write to depth buffer for background sky

    float dayProgress = (timeOfDay - 6.0f) / 12.0f;
    float noonWeight = sinf(dayProgress * (float)M_PI);

    // Horizon Color: warm golden dawn/dusk to bright pale cyan noon
    float horizR = 0.85f * (1.0f - noonWeight) + 0.65f * noonWeight;
    float horizG = 0.55f * (1.0f - noonWeight) + 0.80f * noonWeight;
    float horizB = 0.35f * (1.0f - noonWeight) + 0.95f * noonWeight;

    // Zenith Color: deep sunset amber or rich sky blue
    float zenithR = 0.40f * (1.0f - noonWeight) + 0.18f * noonWeight;
    float zenithG = 0.28f * (1.0f - noonWeight) + 0.45f * noonWeight;
    float zenithB = 0.50f * (1.0f - noonWeight) + 0.90f * noonWeight;

    // Hemispherical sky dome
    float radius = 135.0f;
    int rings = 12;
    int sectors = 24;

    for (int r = 0; r < rings; ++r) {
        float lat0 = (float)r * 0.5f * (float)M_PI / (float)rings;
        float lat1 = (float)(r + 1) * 0.5f * (float)M_PI / (float)rings;

        float sin0 = sinf(lat0); float cos0 = cosf(lat0);
        float sin1 = sinf(lat1); float cos1 = cosf(lat1);

        float t0 = (float)r / (float)rings;
        float t1 = (float)(r + 1) / (float)rings;

        glBegin(GL_QUAD_STRIP);
        for (int s = 0; s <= sectors; ++s) {
            float lon = (float)s * 2.0f * (float)M_PI / (float)sectors;
            float sinLon = sinf(lon);
            float cosLon = cosf(lon);

            // Ring 1 vertex
            glColor3f(horizR * (1.0f - t1) + zenithR * t1,
                      horizG * (1.0f - t1) + zenithG * t1,
                      horizB * (1.0f - t1) + zenithB * t1);
            glVertex3f(radius * cos1 * cosLon, radius * sin1, radius * cos1 * sinLon);

            // Ring 0 vertex
            glColor3f(horizR * (1.0f - t0) + zenithR * t0,
                      horizG * (1.0f - t0) + zenithG * t0,
                      horizB * (1.0f - t0) + zenithB * t0);
            glVertex3f(radius * cos0 * cosLon, radius * sin0, radius * cos0 * sinLon);
        }
        glEnd();
    }

    glPopAttrib();
}
