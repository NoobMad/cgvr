# Agrivoltaic Farming & Solar Land-Use Optimization Simulator Using OpenGL

Aligned with **United Nations Sustainable Development Goal 7 (Affordable and Clean Energy)** and **SDG 2 (Zero Hunger)**.

Developed in C++ using OpenGL, FreeGLUT, and GLU.

## Download

**Windows x64 build (no installer, no runtime required):**
[cgvr-windows-x64-v1.0.0.zip](https://github.com/NoobMad/cgvr/releases/download/v1.0.0/cgvr-windows-x64-v1.0.0.zip)
— extract and run `AgrivoltaicSimulator.exe`. All releases: [Releases page](https://github.com/NoobMad/cgvr/releases).

---

## 1. Project Overview

Agricultural land is facing dual demand: feeding a growing global population while delivering clean renewable energy. Conventional ground-mounted solar farms often consume fertile farmland, displacing food crops.

**Agrivoltaics (APV)** is a dual-land-use solution that elevates photovoltaic (PV) solar panels above agricultural crops. This simulator interactively models:
* How solar panel height ($H$), tilt angle ($\alpha$), and row spacing pitch ($D$) influence sunlight availability on underlying crops.
* The celestial diurnal trajectory of the sun across the sky and realistic dynamic shadows cast onto the ground.
* Real-time analytical crop sunlight availability and Photosynthetically Active Radiation (PAR) distribution.
* Quantitative electric energy generation (kW and kWh) and avoided $CO_2$ emissions.
* The **Land Equivalent Ratio (LER)**, proving when and how co-locating solar panels with shade-tolerant crops achieves agricultural-energy synergy ($\text{LER} > 1.0$).

---

## 2. UN Sustainable Development Goals Alignment

* **UN SDG 7 (Affordable and Clean Energy):** Maximizes renewable electricity generation by simulating tilt optimization, diurnal tracking, and PV capacity factors.
* **UN SDG 2 (Zero Hunger):** Protects crop yields, reduces soil evapotranspiration, and prevents agricultural displacement through engineered panel spacing and elevation.

---

## 3. Key Graphics & Simulation Features

1. **3D Agricultural Environment:**
   * Fertile soil beds with individual 3D procedural crop plants (stalks, foliage discs).
   * Surrounding pasture landscape, gravel farm tractor roads, perimeter fences.
   * Glistening blue irrigation canal with reflective banks and wooden crossing bridge.
   * Farm infrastructure: Red agricultural barn with pitched gable roof and white trim, corrugated metal grain silo, and deciduous perimeter trees.
   * Hemispherical sky dome with dynamic diurnal color gradients (warm golden sunrise/sunset to azure midday).

2. **Solar Trajectory & Planar Shadow Pipeline:**
   * Celestial sun arc based on time of day (6:00 AM to 6:00 PM).
   * **Blinn's Planar Shadow Projection Algorithm**: Casts exact, translucent planar shadows ($Y = 0$) with alpha blending and polygon offsetting to prevent Z-fighting.
   * Dynamic lighting via OpenGL `GL_LIGHT0` (ambient, diffuse, and specular color temperature shifting continuously throughout the day).

3. **Solar PV Rack Modeling:**
   * Dual vertical galvanized steel stanchions with concrete footings.
   * Horizontal torque purlin beams.
   * Photovoltaic panels with silicon cell textures, metallic frames, and dynamic yellow specular sheen when directly facing the sun.

4. **Analytical Crop Sunlight Heatmap:**
   * Real-time ray-quad intersection tests between discrete crop patches and tilted PV panels.
   * **Heatmap Mode (`[C]` key):**
     * **Green:** Optimal Sunlight ($\ge 85\%$)
     * **Yellow-Green:** Moderate Sunlit ($\ge 50\%$)
     * **Amber/Orange:** Reduced Sunlight ($\ge 25\%$)
     * **Red/Brown:** Severe Persistent Shade ($< 25\%$)

5. **2D Heads-Up Display (HUD) Dashboard:**
   * Real-time telemetry: Solar power (kW), cumulative energy (kWh), $CO_2$ offset (kg).
   * Crop sunlight fraction (%), shaded area (%), estimated yield potential (%).
   * **Land Equivalent Ratio (LER)** gauge.
   * Parameter status bars and keyboard shortcut legend.

---

## 4. Interactive Keyboard & Mouse Controls

| Control / Key | Action |
| :--- | :--- |
| **`[Left Mouse Drag]`** | Orbit camera around agricultural field |
| **`[Right Mouse Drag / Wheel]`** | Zoom camera in / out |
| **`[W / X]`** | Move camera forward / backward |
| **`[A / D]`** | Move camera left / right |
| **`[Page Up / Page Down]`** | Move camera elevation up / down |
| **`[V / v]`** | Cycle camera views (Orbit $\to$ Top-Down $\to$ First-Person) |
| **`[H / h]`** | Increase / Decrease Solar Panel Clearance Height ($1.2m - 5.5m$) |
| **`[T / t]`** | Increase / Decrease Panel Tilt Angle ($0^\circ - 65^\circ$) |
| **`[R / r]`** | Increase / Decrease Row Spacing Pitch ($2.8m - 12.0m$) |
| **`[Space]`** | Play / Pause Celestial Sun Movement |
| **`[+ / -]`** | Scrub Time of Day forward / backward |
| **`[1, 2, 3]`** | Set Simulation Speed ($0.25\times$, $0.75\times$, $2.0\times$) |
| **`[C / c]`** | Toggle Crop Sunlight Heatmap Colorization |
| **`[S / s]`** | Toggle Dynamic Planar Shadows |
| **`[Tab]`** | Toggle 2D Statistics HUD Dashboard |
| **`[F1]`** | Benchmark: **Monoculture Farming** ($100\%$ crop, no PV) |
| **`[F2]`** | Benchmark: **Conventional Ground Solar** (Dense PV, no crops) |
| **`[F3]`** | Benchmark: **Agrivoltaic Balanced** (Recommended dual harvest) |
| **`[F4]`** | Benchmark: **High-Clearance APV** (Tractor-ready clearance) |
| **`[Backspace]`** | Reset parameters to defaults |
| **`[Esc]`** | Exit Simulator |

---

## 5. System Architecture & Directory Structure

```
cgvr/
├── build.bat                  // One-click Windows build script
├── Makefile                   // Standard makefile
├── README.md                  // Project documentation
├── include/                   // Header files
│   ├── Camera.h
│   ├── CropSystem.h
│   ├── Dashboard.h
│   ├── Environment.h
│   ├── ShadowMatrix.h
│   ├── SimulationEngine.h
│   ├── SolarArray.h
│   └── SunLight.h
├── src/                       // Source implementations
│   ├── Camera.cpp
│   ├── CropSystem.cpp
│   ├── Dashboard.cpp
│   ├── Environment.cpp
│   ├── main.cpp
│   ├── ShadowMatrix.cpp
│   ├── SimulationEngine.cpp
│   ├── SolarArray.cpp
│   └── SunLight.cpp
└── external/
    └── freeglut/              // Bundled FreeGLUT include, lib, bin
```

> **Note:** `AgrivoltaicSimulator.exe` and `freeglut.dll` are build outputs and are not
> tracked in git (see `.gitignore`). Build them locally with `build.bat` or `make`.

---

## 6. Building & Running

### Requirements
* Windows 10/11
* MinGW-w64 (`g++` supporting C++11 or higher)
* OpenGL & FreeGLUT (FreeGLUT headers, libraries, and DLL are bundled in `external/freeglut/`)

### Quick Compilation:
Run the build script:
```cmd
build.bat
```
Or with `make`:
```cmd
make
```

### Running the Simulator:
The executable needs the FreeGLUT runtime DLL beside it. Copy it once after building:
```cmd
copy external\freeglut\bin\freeglut.dll .
```
Then double-click `AgrivoltaicSimulator.exe` or launch from terminal:
```cmd
.\AgrivoltaicSimulator.exe
```
