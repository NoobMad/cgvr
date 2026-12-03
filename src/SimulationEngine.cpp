#include "SimulationEngine.h"
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

SimulationEngine::SimulationEngine() {
    initBenchmarks();
    reset();
}

void SimulationEngine::initBenchmarks() {
    benchmarks[SCENARIO_AGRIVOLTAIC_BALANCED] = {
        "Agrivoltaic Balanced (Dual Harvest)",
        3.2f, 28.0f, 6.5f, 155.0f, 86.0f, 1.45f
    };

    benchmarks[SCENARIO_MONOCULTURE_FARMING] = {
        "Monoculture Farming (Crops Only)",
        0.0f, 0.0f, 0.0f, 0.0f, 100.0f, 1.00f
    };

    benchmarks[SCENARIO_CONVENTIONAL_SOLAR] = {
        "Conventional Ground Solar (Dense PV)",
        1.5f, 32.0f, 3.5f, 220.0f, 12.0f, 1.12f
    };

    benchmarks[SCENARIO_HIGH_CLEARANCE_APV] = {
        "High-Clearance Agrivoltaics (Tractor-Ready)",
        4.5f, 24.0f, 8.5f, 128.0f, 94.0f, 1.51f
    };
}

const ScenarioMetrics& SimulationEngine::getBenchmark(SimulationScenario sc) const {
    int idx = std::max(0, std::min(3, (int)sc));
    return benchmarks[idx];
}

void SimulationEngine::reset() {
    currentScenario = SCENARIO_AGRIVOLTAIC_BALANCED;
    instantaneousPowerKW = 0.0f;
    cumulativeEnergyKWh = 0.0f;
    solarIrradiance = 0.0f;
    incidenceAngleDeg = 0.0f;
    cropYieldEstimate = 86.0f;
    landEquivalentRatio = 1.45f;
    carbonOffsetKg = 0.0f;
}

void SimulationEngine::applyScenario(SimulationScenario scenario, SolarArray& array, CropSystem& crops) {
    currentScenario = scenario;
    const auto& bm = benchmarks[scenario];

    if (scenario == SCENARIO_MONOCULTURE_FARMING) {
        array.setVisible(false);
    } else {
        array.setVisible(true);
        array.setHeight(bm.panelHeight);
        array.setTiltAngle(bm.panelTilt);
        array.setRowSpacing(bm.rowSpacing);
    }

    crops.reset();
}

void SimulationEngine::update(float deltaTime, const SunLight& sun, const SolarArray& array, const CropSystem& crops) {
    recalculateMetrics(sun, array, crops, deltaTime);
}

void SimulationEngine::recalculateMetrics(const SunLight& sun, const SolarArray& array, const CropSystem& crops, float deltaTime) {
    float sunElev = sun.getElevationAngle();
    float timeHours = sun.getTimeOfDay();

    // 1. Solar Irradiance Model (Clear-sky direct beam + diffuse)
    if (sunElev > 0.0f && timeHours >= 6.0f && timeHours <= 18.0f) {
        float elevRad = sunElev * (float)M_PI / 180.0f;
        // Peak terrestrial irradiance around 1000 W/m2 at zenith
        solarIrradiance = 1050.0f * powf(sinf(elevRad), 1.15f);
    } else {
        solarIrradiance = 0.0f;
    }

    // 2. Solar Panel Incidence Angle & Power
    if (!array.getVisible() || solarIrradiance <= 0.0f) {
        instantaneousPowerKW = 0.0f;
        incidenceAngleDeg = 90.0f;
    } else {
        float norm[3];
        array.getPanelNormal(norm);

        float sunDir[3];
        sun.getSunDirection(sunDir);

        float cosInc = norm[0] * sunDir[0] + norm[1] * sunDir[1] + norm[2] * sunDir[2];
        cosInc = std::max(0.0f, std::min(1.0f, cosInc));

        incidenceAngleDeg = acosf(cosInc) * 180.0f / (float)M_PI;

        // Total PV surface area
        // 20 tables * 5.44 m2 per table = ~108.8 m2
        float totalArea = (float)array.getTotalPanels() * 5.44f;
        float pvEfficiency = 0.205f; // 20.5% standard monocrystalline efficiency
        float performanceRatio = 0.85f; // Inverter, cable, dust losses

        // Instantaneous power in kW
        instantaneousPowerKW = (totalArea * solarIrradiance * cosInc * pvEfficiency * performanceRatio) / 1000.0f;
    }

    // Accumulate energy (kWh) over simulated time
    if (sun.getIsPlaying()) {
        float simulatedHoursElapsed = sun.getTimeSpeed() * deltaTime;
        cumulativeEnergyKWh += instantaneousPowerKW * simulatedHoursElapsed;
        carbonOffsetKg = cumulativeEnergyKWh * 0.70f; // 0.70 kg CO2 / kWh green energy offset
    }

    // 3. Crop Yield & Health Estimation
    float avgLight = crops.getAverageSunlight();
    if (!array.getVisible()) {
        // Monoculture baseline
        cropYieldEstimate = 100.0f;
    } else {
        // Agrivoltaic crop response curve:
        // Optimum for cool-season vegetables (lettuce, spinach, berries) occurs around 70-85% light
        if (avgLight >= 0.70f) {
            cropYieldEstimate = 88.0f + 12.0f * ((avgLight - 0.70f) / 0.30f);
        } else if (avgLight >= 0.40f) {
            cropYieldEstimate = 65.0f + 23.0f * ((avgLight - 0.40f) / 0.30f);
        } else {
            cropYieldEstimate = std::max(10.0f, 65.0f * (avgLight / 0.40f));
        }
    }

    // 4. Land Equivalent Ratio (LER) Computation
    // LER = (Agri Yield / Mono Yield) + (Solar Yield / Pure Solar Yield)
    float agriRatio = cropYieldEstimate / 100.0f;
    float solarRatio = (array.getVisible()) ? (instantaneousPowerKW / 24.0f) : 0.0f;
    landEquivalentRatio = agriRatio + solarRatio;
}
