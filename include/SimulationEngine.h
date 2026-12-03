#ifndef SIMULATIONENGINE_H
#define SIMULATIONENGINE_H

#include <string>
#include "SolarArray.h"
#include "CropSystem.h"
#include "SunLight.h"

enum SimulationScenario {
    SCENARIO_AGRIVOLTAIC_BALANCED = 0,
    SCENARIO_MONOCULTURE_FARMING = 1,
    SCENARIO_CONVENTIONAL_SOLAR = 2,
    SCENARIO_HIGH_CLEARANCE_APV = 3
};

struct ScenarioMetrics {
    std::string name;
    float panelHeight;
    float panelTilt;
    float rowSpacing;
    float dailyEnergyKWh;
    float cropYieldPercent;
    float landEquivalentRatio;
};

class SimulationEngine {
public:
    SimulationEngine();

    void reset();
    void update(float deltaTime, const SunLight& sun, const SolarArray& array, const CropSystem& crops);

    // Apply specific benchmark presets
    void applyScenario(SimulationScenario scenario, SolarArray& array, CropSystem& crops);
    SimulationScenario getCurrentScenario() const { return currentScenario; }

    // Live Metrics Getters
    float getInstantaneousPowerKW() const { return instantaneousPowerKW; }
    float getCumulativeEnergyKWh() const { return cumulativeEnergyKWh; }
    float getSolarIrradiance() const { return solarIrradiance; }
    float getIncidenceAngleDeg() const { return incidenceAngleDeg; }
    float getCropYieldEstimate() const { return cropYieldEstimate; }
    float getLandEquivalentRatio() const { return landEquivalentRatio; }
    float getCarbonOffsetKg() const { return carbonOffsetKg; }

    // Baseline benchmarks
    const ScenarioMetrics& getBenchmark(SimulationScenario sc) const;

private:
    SimulationScenario currentScenario;

    // Real-time calculated values
    float instantaneousPowerKW;
    float cumulativeEnergyKWh;
    float solarIrradiance;       // W/m^2
    float incidenceAngleDeg;
    float cropYieldEstimate;     // Percentage (0% to 100%)
    float landEquivalentRatio;   // LER: > 1.0 indicates dual land-use synergy
    float carbonOffsetKg;        // Estimated kg CO2 avoided (0.7 kg/kWh)

    // Benchmark comparison metrics
    ScenarioMetrics benchmarks[4];

    void initBenchmarks();
    void recalculateMetrics(const SunLight& sun, const SolarArray& array, const CropSystem& crops, float deltaTime);
};

#endif // SIMULATIONENGINE_H
