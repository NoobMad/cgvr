#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <GL/glut.h>
#include <string>
#include "SimulationEngine.h"
#include "SolarArray.h"
#include "CropSystem.h"
#include "SunLight.h"

class Dashboard {
public:
    Dashboard();

    void render(int windowWidth, int windowHeight,
                const SunLight& sun,
                const SolarArray& array,
                const CropSystem& crops,
                const SimulationEngine& sim,
                bool showShadows,
                bool showHeatmap);

    void toggleVisible() { isVisible = !isVisible; }
    bool getVisible() const { return isVisible; }

    void toggleHelp() { showHelp = !showHelp; }
    bool getShowHelp() const { return showHelp; }

private:
    bool isVisible;
    bool showHelp;

    void drawText(float x, float y, const std::string& text, void* font = GLUT_BITMAP_HELVETICA_12, float r = 1.0f, float g = 1.0f, float b = 1.0f);
    void drawPanel(float x, float y, float w, float h, float bgAlpha = 0.85f, float borderR = 0.3f, float borderG = 0.5f, float borderB = 0.7f);
    void drawProgressBar(float x, float y, float w, float h, float fraction, float r, float g, float b);
    void drawBadge(float x, float y, float w, float h, const std::string& label, float r, float g, float b);
};

#endif // DASHBOARD_H
