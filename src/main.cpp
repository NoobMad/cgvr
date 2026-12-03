#include <GL/glut.h>
#include <iostream>
#include "Camera.h"
#include "SunLight.h"
#include "SolarArray.h"
#include "CropSystem.h"
#include "Environment.h"
#include "ShadowMatrix.h"
#include "SimulationEngine.h"
#include "Dashboard.h"

// Window Dimensions
int windowWidth = 1280;
int windowHeight = 720;

// Application Subsystems
Camera camera;
SunLight sun;
SolarArray solarArray;
CropSystem cropSystem;
Environment environment;
SimulationEngine simEngine;
Dashboard dashboard;

// Visual Options
bool showShadows = true;
bool showHeatmap = false;

// Ground plane for planar shadow projection: y = 0.03f
const float groundPlane[4] = { 0.0f, 1.0f, 0.0f, -0.03f };

// Frame timing
int lastTimeMs = 0;

void initOpenGL() {
    glClearColor(0.6f, 0.8f, 0.95f, 1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    // Smooth shading & color tracking
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);

    // Blending for shadows & HUD
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Apply default balanced agrivoltaic scenario
    simEngine.applyScenario(SCENARIO_AGRIVOLTAIC_BALANCED, solarArray, cropSystem);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 1. Setup Camera Transformation
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.applyView();

    // 2. Render Sky Dome with dynamic diurnal gradient
    float lightPos[4];
    sun.getLightPosition(lightPos);
    environment.renderSkyDome(sun.getTimeOfDay(), lightPos);

    // 3. Apply Sun Directional Lighting & Render Sun
    sun.applyLighting();
    sun.renderSun();

    // 4. Render Agricultural Terrain & Farm Infrastructure
    environment.renderTerrain();
    environment.renderIrrigationCanal();
    environment.renderAgriculturalStructures();
    environment.renderPerimeterFence();

    // 5. Render Crop Field & Vegetation (Realistic Green or Sunlight Heatmap)
    cropSystem.render(showHeatmap);

    // 6. Render Elevated Agrivoltaic Solar Racks & PV Modules
    float sunDir[3];
    sun.getSunDirection(sunDir);
    solarArray.render(sunDir);

    // 7. Render Realistic Planar Shadows (Blinn Projection Algorithm)
    if (showShadows && solarArray.getVisible() && sun.getElevationAngle() > 2.0f) {
        float shadowMat[16];
        computeShadowMatrix(shadowMat, lightPos, groundPlane);

        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT | GL_DEPTH_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_CULL_FACE);

        // Polygon offset to avoid Z-fighting with ground plane
        glEnable(GL_POLYGON_OFFSET_FILL);
        glPolygonOffset(-2.0f, -2.0f);

        // Dark charcoal translucent shadow
        glColor4f(0.06f, 0.07f, 0.09f, 0.65f);

        glPushMatrix();
        glMultMatrixf(shadowMat);
        solarArray.renderShadowGeometry();
        glPopMatrix();

        glPopAttrib();
    }

    // 8. Render 2D Statistics & Telemetry Dashboard Overlay
    dashboard.render(windowWidth, windowHeight, sun, solarArray, cropSystem, simEngine, showShadows, showHeatmap);

    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    windowWidth = w;
    windowHeight = h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.5f, 500.0f);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int value) {
    (void)value;
    int currentTimeMs = glutGet(GLUT_ELAPSED_TIME);
    if (lastTimeMs == 0) lastTimeMs = currentTimeMs;
    float deltaTime = (currentTimeMs - lastTimeMs) / 1000.0f;
    lastTimeMs = currentTimeMs;

    // Clamp delta time to avoid large jumps
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    // Update Sun Position
    sun.update(deltaTime);

    // Update Crop Light Availability & Analytical Shadow Intersection
    float sunDir[3];
    sun.getSunDirection(sunDir);
    bool isSunUp = (sun.getElevationAngle() > 0.0f);
    cropSystem.updateSunlight(sunDir, solarArray.getPanelQuads(), isSunUp);

    // Update Energy Generation & Optimization Metrics
    simEngine.update(deltaTime, sun, solarArray, cropSystem);

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0); // ~60 FPS
}

void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        // Solar Panel Height Controls
        case 'H':
            solarArray.adjustHeight(0.20f);
            break;
        case 'h':
            solarArray.adjustHeight(-0.20f);
            break;

        // Solar Panel Tilt Angle Controls
        case 'T':
            solarArray.adjustTiltAngle(2.5f);
            break;
        case 't':
            solarArray.adjustTiltAngle(-2.5f);
            break;

        // Solar Row Spacing / Pitch Controls
        case 'R':
            solarArray.adjustRowSpacing(0.40f);
            break;
        case 'r':
            solarArray.adjustRowSpacing(-0.40f);
            break;

        // Sun & Simulation Time Controls
        case ' ': // Play / Pause
            sun.togglePlayPause();
            break;
        case '+':
        case '=':
            sun.setTimeOfDay(sun.getTimeOfDay() + 0.35f);
            break;
        case '-':
        case '_':
            sun.setTimeOfDay(sun.getTimeOfDay() - 0.35f);
            break;
        case '1':
            sun.setTimeSpeed(0.25f);
            break;
        case '2':
            sun.setTimeSpeed(0.75f);
            break;
        case '3':
            sun.setTimeSpeed(2.0f);
            break;

        // Visualization Modes
        case 'C':
        case 'c':
            showHeatmap = !showHeatmap;
            break;
        case 'S':
        case 's':
            showShadows = !showShadows;
            break;

        // Camera Views
        case 'V':
        case 'v': {
            CameraMode mode = camera.getMode();
            if (mode == CAM_ORBIT) camera.setMode(CAM_TOP_DOWN);
            else if (mode == CAM_TOP_DOWN) camera.setMode(CAM_FIRST_PERSON);
            else camera.setMode(CAM_ORBIT);
            break;
        }

        // Camera Navigation (First Person / Orbit)
        case 'w':
        case 'W':
            camera.moveForward(1.5f);
            break;
        case 'x':
        case 'X':
            camera.moveForward(-1.5f);
            break;
        case 'a':
        case 'A':
            camera.moveRight(-1.5f);
            break;
        case 'd':
        case 'D':
            camera.moveRight(1.5f);
            break;

        // HUD Toggle
        case 9: // Tab key
            dashboard.toggleVisible();
            break;

        // Reset
        case 8: // Backspace
            camera.reset();
            solarArray.reset();
            cropSystem.reset();
            simEngine.reset();
            sun.setTimeOfDay(12.0f);
            break;

        // Exit
        case 27: // Escape
            exit(0);
            break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {
    (void)x; (void)y;
    switch (key) {
        // Benchmark Scenarios
        case GLUT_KEY_F1: // Monoculture Farming
            simEngine.applyScenario(SCENARIO_MONOCULTURE_FARMING, solarArray, cropSystem);
            break;
        case GLUT_KEY_F2: // Conventional Solar
            simEngine.applyScenario(SCENARIO_CONVENTIONAL_SOLAR, solarArray, cropSystem);
            break;
        case GLUT_KEY_F3: // Agrivoltaic Balanced
            simEngine.applyScenario(SCENARIO_AGRIVOLTAIC_BALANCED, solarArray, cropSystem);
            break;
        case GLUT_KEY_F4: // High Clearance APV
            simEngine.applyScenario(SCENARIO_HIGH_CLEARANCE_APV, solarArray, cropSystem);
            break;

        // Camera Movement with Arrow Keys
        case GLUT_KEY_UP:
            camera.moveForward(2.0f);
            break;
        case GLUT_KEY_DOWN:
            camera.moveForward(-2.0f);
            break;
        case GLUT_KEY_LEFT:
            camera.moveRight(-2.0f);
            break;
        case GLUT_KEY_RIGHT:
            camera.moveRight(2.0f);
            break;
        case GLUT_KEY_PAGE_UP:
            camera.moveUp(1.5f);
            break;
        case GLUT_KEY_PAGE_DOWN:
            camera.moveUp(-1.5f);
            break;
    }
    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y) {
    // Mouse wheel support (buttons 3 and 4 in GLUT)
    if (button == 3 && state == GLUT_DOWN) {
        camera.onMouseWheel(button, 1, x, y);
    } else if (button == 4 && state == GLUT_DOWN) {
        camera.onMouseWheel(button, -1, x, y);
    } else {
        camera.onMouseDown(button, state, x, y);
    }
    glutPostRedisplay();
}

void mouseMotion(int x, int y) {
    camera.onMouseMove(x, y);
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(100, 80);
    glutCreateWindow("Agrivoltaic Farming & Solar Land-Use Optimization Simulator - UN SDG 7 & 2");

    initOpenGL();

    // Register Callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, timer, 0);

    std::cout << "=========================================================================\n";
    std::cout << " AGRIVOLTAIC FARMING & SOLAR LAND-USE OPTIMIZATION SIMULATOR USING OPENGL\n";
    std::cout << " Aligned with UN SDG 7 (Clean Energy) & UN SDG 2 (Zero Hunger)\n";
    std::cout << "=========================================================================\n";
    std::cout << " [H / h]       : Increase / Decrease Solar Panel Height\n";
    std::cout << " [T / t]       : Increase / Decrease Panel Tilt Angle\n";
    std::cout << " [R / r]       : Increase / Decrease Row Spacing Pitch\n";
    std::cout << " [Space]       : Play / Pause Sun Celestial Movement\n";
    std::cout << " [+ / -]       : Scrub Sun Time of Day (Morning to Evening)\n";
    std::cout << " [1, 2, 3]     : Animation Speed (0.25x, 0.75x, 2.0x)\n";
    std::cout << " [C / c]       : Toggle Crop Sunlight Heatmap Mode\n";
    std::cout << " [S / s]       : Toggle Dynamic Planar Shadows\n";
    std::cout << " [V / v]       : Switch Camera View (Orbit, Top-Down, First-Person)\n";
    std::cout << " [F1 - F4]     : Switch Benchmark Presets (Mono, Solar, APV, High-APV)\n";
    std::cout << " [Tab]         : Toggle Statistics HUD Overlay\n";
    std::cout << " [Backspace]   : Reset Parameters to Default\n";
    std::cout << " [Esc]         : Exit Simulator\n";
    std::cout << "=========================================================================\n";

    glutMainLoop();
    return 0;
}
