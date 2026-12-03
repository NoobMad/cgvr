#include "Dashboard.h"
#include <cstdio>
#include <cmath>

Dashboard::Dashboard() {
    isVisible = true;
    showHelp = true;
}

void Dashboard::drawText(float x, float y, const std::string& text, void* font, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(font, c);
    }
}

void Dashboard::drawPanel(float x, float y, float w, float h, float bgAlpha, float borderR, float borderG, float borderB) {
    // Semi-transparent dark slate backdrop
    glColor4f(0.06f, 0.08f, 0.12f, bgAlpha);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    // Subtle outline border
    glColor4f(borderR, borderG, borderB, 0.85f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
    glLineWidth(1.0f);
}

void Dashboard::drawProgressBar(float x, float y, float w, float h, float fraction, float r, float g, float b) {
    fraction = std::max(0.0f, std::min(1.0f, fraction));

    // Background track
    glColor4f(0.18f, 0.20f, 0.25f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    // Active filled progress
    glColor4f(r, g, b, 0.95f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w * fraction, y);
    glVertex2f(x + w * fraction, y + h);
    glVertex2f(x, y + h);
    glEnd();

    // Outline
    glColor4f(0.5f, 0.5f, 0.5f, 0.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void Dashboard::drawBadge(float x, float y, float w, float h, const std::string& label, float r, float g, float b) {
    glColor4f(r * 0.3f, g * 0.3f, b * 0.3f, 0.85f);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    glColor4f(r, g, b, 0.9f);
    glLineWidth(1.2f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    drawText(x + 8.0f, y + (h - 10.0f) * 0.5f, label, GLUT_BITMAP_HELVETICA_10, r, g, b);
}

void Dashboard::render(int windowWidth, int windowHeight,
                       const SunLight& sun,
                       const SolarArray& array,
                       const CropSystem& crops,
                       const SimulationEngine& sim,
                       bool showShadows,
                       bool showHeatmap) {
    if (!isVisible) return;

    // Save OpenGL 3D projection & modelview matrices
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LINE_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, windowWidth, 0, windowHeight);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    char buf[256];

    // ==========================================
    // 1. TOP HEADER BANNER (Title & UN SDG Badges)
    // ==========================================
    float headerH = 68.0f;
    drawPanel(15.0f, windowHeight - headerH - 12.0f, windowWidth - 30.0f, headerH, 0.88f, 0.25f, 0.45f, 0.65f);

    drawText(28.0f, windowHeight - 34.0f,
             "AGRIVOLTAIC FARMING & SOLAR LAND-USE OPTIMIZATION SIMULATOR",
             GLUT_BITMAP_HELVETICA_18, 0.95f, 0.98f, 1.0f);

    drawBadge(28.0f, windowHeight - 68.0f, 155.0f, 22.0f, "UN SDG 7: CLEAN ENERGY", 0.95f, 0.80f, 0.20f);
    drawBadge(192.0f, windowHeight - 68.0f, 140.0f, 22.0f, "UN SDG 2: ZERO HUNGER", 0.35f, 0.85f, 0.40f);

    // Current Time display
    int hours = (int)sun.getTimeOfDay();
    int mins = (int)((sun.getTimeOfDay() - hours) * 60.0f);
    const char* ampm = (hours >= 12) ? "PM" : "AM";
    int displayHours = (hours > 12) ? (hours - 12) : (hours == 0 ? 12 : hours);
    snprintf(buf, sizeof(buf), "Simulated Time: %02d:%02d %s | Sun Elev: %.1f deg %s",
             displayHours, mins, ampm,
             sun.getElevationAngle(),
             sun.getIsPlaying() ? "[ANIMATING]" : "[PAUSED]");
    drawText(windowWidth - 440.0f, windowHeight - 42.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.75f, 0.90f, 1.0f);

    // ==========================================
    // 2. LEFT TELEMETRY PANEL (Real-time Physics)
    // ==========================================
    float panelW = 340.0f;
    float panelH = 360.0f;
    float leftX = 15.0f;
    float leftY = windowHeight - headerH - panelH - 24.0f;
    drawPanel(leftX, leftY, panelW, panelH, 0.85f, 0.20f, 0.60f, 0.50f);

    drawText(leftX + 16.0f, leftY + panelH - 26.0f, "LIVE SIMULATION TELEMETRY", GLUT_BITMAP_HELVETICA_12, 0.35f, 0.90f, 0.70f);

    // Instantaneous PV Power
    snprintf(buf, sizeof(buf), "Solar Power Output: %.2f kW", sim.getInstantaneousPowerKW());
    drawText(leftX + 16.0f, leftY + panelH - 54.0f, buf, GLUT_BITMAP_HELVETICA_12, 1.0f, 0.90f, 0.30f);
    drawProgressBar(leftX + 16.0f, leftY + panelH - 68.0f, panelW - 32.0f, 10.0f,
                    sim.getInstantaneousPowerKW() / 25.0f, 1.0f, 0.85f, 0.20f);

    // Cumulative Solar Energy & CO2
    snprintf(buf, sizeof(buf), "Cumulative Energy: %.1f kWh", sim.getCumulativeEnergyKWh());
    drawText(leftX + 16.0f, leftY + panelH - 96.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.90f, 0.90f, 0.95f);

    snprintf(buf, sizeof(buf), "Avoided CO2: %.1f kg CO2", sim.getCarbonOffsetKg());
    drawText(leftX + 16.0f, leftY + panelH - 118.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.55f, 0.85f, 0.55f);

    snprintf(buf, sizeof(buf), "Solar Irradiance: %.0f W/m^2 (Incidence: %.1f deg)",
             sim.getSolarIrradiance(), sim.getIncidenceAngleDeg());
    drawText(leftX + 16.0f, leftY + panelH - 142.0f, buf, GLUT_BITMAP_HELVETICA_10, 0.75f, 0.78f, 0.82f);

    // Divider line
    glColor4f(0.3f, 0.35f, 0.40f, 0.5f);
    glBegin(GL_LINES);
    glVertex2f(leftX + 16.0f, leftY + panelH - 156.0f);
    glVertex2f(leftX + panelW - 16.0f, leftY + panelH - 156.0f);
    glEnd();

    // Agricultural Crop Metrics
    snprintf(buf, sizeof(buf), "Crop Sunlight Availability: %.1f%%", crops.getAverageSunlight() * 100.0f);
    drawText(leftX + 16.0f, leftY + panelH - 178.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.35f, 0.95f, 0.45f);
    drawProgressBar(leftX + 16.0f, leftY + panelH - 192.0f, panelW - 32.0f, 10.0f,
                    crops.getAverageSunlight(), 0.25f, 0.85f, 0.30f);

    snprintf(buf, sizeof(buf), "Shaded Canopy Area: %.1f%%", crops.getShadedPercentage());
    drawText(leftX + 16.0f, leftY + panelH - 216.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.85f, 0.70f, 0.45f);

    snprintf(buf, sizeof(buf), "Estimated Crop Yield Potential: %.1f%%", sim.getCropYieldEstimate());
    drawText(leftX + 16.0f, leftY + panelH - 238.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.40f, 0.88f, 0.95f);

    // Divider line
    glColor4f(0.3f, 0.35f, 0.40f, 0.5f);
    glBegin(GL_LINES);
    glVertex2f(leftX + 16.0f, leftY + panelH - 252.0f);
    glVertex2f(leftX + panelW - 16.0f, leftY + panelH - 252.0f);
    glEnd();

    // Land Equivalent Ratio (LER) Dual Synergy Indicator
    float ler = sim.getLandEquivalentRatio();
    snprintf(buf, sizeof(buf), "Land Equivalent Ratio (LER): %.2f", ler);
    drawText(leftX + 16.0f, leftY + panelH - 276.0f, buf, GLUT_BITMAP_HELVETICA_12, 1.0f, 1.0f, 1.0f);

    if (ler >= 1.35f) {
        drawBadge(leftX + 16.0f, leftY + panelH - 310.0f, panelW - 32.0f, 24.0f,
                  "STATUS: OPTIMAL DUAL CO-LOCATION SYNERGY", 0.20f, 0.95f, 0.35f);
    } else if (ler >= 1.05f) {
        drawBadge(leftX + 16.0f, leftY + panelH - 310.0f, panelW - 32.0f, 24.0f,
                  "STATUS: MODERATE AGRIVOLTAIC SYNERGY", 0.85f, 0.85f, 0.25f);
    } else {
        drawBadge(leftX + 16.0f, leftY + panelH - 310.0f, panelW - 32.0f, 24.0f,
                  "STATUS: SEGREGATED LAND CONFLICT", 0.95f, 0.35f, 0.25f);
    }

    drawText(leftX + 16.0f, leftY + 16.0f, "LER > 1.0 proves higher combined harvest per hectare",
             GLUT_BITMAP_HELVETICA_10, 0.65f, 0.70f, 0.75f);

    // ==========================================
    // 3. RIGHT PANEL (Active Setup & Presets)
    // ==========================================
    float rightW = 320.0f;
    float rightH = 360.0f;
    float rightX = windowWidth - rightW - 15.0f;
    float rightY = windowHeight - headerH - rightH - 24.0f;
    drawPanel(rightX, rightY, rightW, rightH, 0.85f, 0.50f, 0.40f, 0.70f);

    drawText(rightX + 16.0f, rightY + rightH - 26.0f, "SOLAR ARRAY CONFIGURATION", GLUT_BITMAP_HELVETICA_12, 0.85f, 0.75f, 1.0f);

    snprintf(buf, sizeof(buf), "Ground Clearance [H]: %.2f m", array.getHeight());
    drawText(rightX + 16.0f, rightY + rightH - 56.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.95f, 0.95f, 0.95f);
    drawProgressBar(rightX + 16.0f, rightY + rightH - 68.0f, rightW - 32.0f, 8.0f,
                    (array.getHeight() - 1.2f) / 4.0f, 0.4f, 0.7f, 1.0f);

    snprintf(buf, sizeof(buf), "Panel Tilt Angle [T]: %.1f deg", array.getTiltAngle());
    drawText(rightX + 16.0f, rightY + rightH - 94.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.95f, 0.95f, 0.95f);
    drawProgressBar(rightX + 16.0f, rightY + rightH - 106.0f, rightW - 32.0f, 8.0f,
                    array.getTiltAngle() / 65.0f, 1.0f, 0.6f, 0.3f);

    snprintf(buf, sizeof(buf), "Row Spacing Pitch [R]: %.2f m", array.getRowSpacing());
    drawText(rightX + 16.0f, rightY + rightH - 132.0f, buf, GLUT_BITMAP_HELVETICA_12, 0.95f, 0.95f, 0.95f);
    drawProgressBar(rightX + 16.0f, rightY + rightH - 144.0f, rightW - 32.0f, 8.0f,
                    (array.getRowSpacing() - 2.8f) / 9.0f, 0.3f, 0.9f, 0.6f);

    snprintf(buf, sizeof(buf), "Total Panels: %d (%d rows x %d racks)",
             array.getTotalPanels(), array.getNumRows(), array.getPanelsPerRow());
    drawText(rightX + 16.0f, rightY + rightH - 168.0f, buf, GLUT_BITMAP_HELVETICA_10, 0.75f, 0.80f, 0.85f);

    // Preset Scenarios
    glColor4f(0.3f, 0.35f, 0.40f, 0.5f);
    glBegin(GL_LINES);
    glVertex2f(rightX + 16.0f, rightY + rightH - 180.0f);
    glVertex2f(rightX + rightW - 16.0f, rightY + rightH - 180.0f);
    glEnd();

    drawText(rightX + 16.0f, rightY + rightH - 200.0f, "BENCHMARK SCENARIOS (F1 - F4):", GLUT_BITMAP_HELVETICA_12, 1.0f, 0.85f, 0.40f);

    int activeSc = (int)sim.getCurrentScenario();
    const char* scLabels[] = {
        "[F1] Monoculture (100% Crop)",
        "[F2] Conventional Solar (Dense PV)",
        "[F3] Agrivoltaic Balanced (Recommended)",
        "[F4] High-Clearance Tractor APV"
    };

    for (int i = 0; i < 4; ++i) {
        float sy = rightY + rightH - 228.0f - i * 26.0f;
        int mappedScenario = (i == 0 ? 1 : (i == 1 ? 2 : (i == 2 ? 0 : 3)));
        bool isCurrent = (mappedScenario == activeSc);

        if (isCurrent) {
            drawBadge(rightX + 16.0f, sy - 4.0f, rightW - 32.0f, 20.0f, scLabels[i], 0.35f, 0.95f, 0.55f);
        } else {
            drawText(rightX + 22.0f, sy + 2.0f, scLabels[i], GLUT_BITMAP_HELVETICA_10, 0.70f, 0.75f, 0.80f);
        }
    }

    snprintf(buf, sizeof(buf), "Visual Toggles: Shadows: %s [S] | Heatmap: %s [C]",
             showShadows ? "ON" : "OFF",
             showHeatmap ? "ON" : "OFF");
    drawText(rightX + 16.0f, rightY + 16.0f, buf, GLUT_BITMAP_HELVETICA_10, 0.80f, 0.85f, 0.90f);

    // ==========================================
    // 4. BOTTOM INTERACTIVE CONTROLS STRIP
    // ==========================================
    float bottomH = 34.0f;
    drawPanel(15.0f, 12.0f, windowWidth - 30.0f, bottomH, 0.90f, 0.30f, 0.40f, 0.55f);

    drawText(26.0f, 22.0f,
             "CONTROLS: [WASD/Drag] Camera Orbit  |  [H/h] Height  |  [T/t] Tilt  |  [R/r] Spacing  |  [Space] Play/Pause Sun  |  [+/-] Scrub  |  [C] Heatmap  |  [S] Shadows  |  [Tab] HUD",
             GLUT_BITMAP_HELVETICA_10, 0.85f, 0.92f, 1.0f);

    // Restore matrices and state
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
}
