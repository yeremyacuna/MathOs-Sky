<div align="center">

<img src="MathOs-Sky_Desktop/Resources/upc_icon.png" alt="UPC" width="120" height="118" />

# MathOs-Sky

### Academic Route Planning with the Travelling Salesperson Problem

[![Status](https://img.shields.io/badge/status-web%20%26%20desktop%20validated-brightgreen)](https://github.com/yeremyacuna/MathOs-Sky)
[![C++](https://img.shields.io/badge/C++-00599C?logo=cplusplus&logoColor=white)](https://github.com/yeremyacuna/MathOs-Sky)
[![Windows Forms](https://img.shields.io/badge/Windows_Forms-0078D4?logo=windows&logoColor=white)](https://github.com/yeremyacuna/MathOs-Sky)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

**Computational Mathematics** • Universidad Peruana de Ciencias Aplicadas (UPC) • Semester 4

[Web demo](https://yeremyacuna.github.io/MathOs-Sky/) • [Releases](https://github.com/yeremyacuna/MathOs-Sky/releases) • [Overview](#overview) • [Installation](#installation)

</div>

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Preview](#preview)
- [Technologies](#technologies)
- [Development Team](#development-team)
- [Repository Structure](#repository-structure)
- [Installation](#installation)
- [Tests and Verification](#tests-and-verification)
- [Contributing](#contributing)
- [License](#license)

## Overview

MathOs-Sky explores academic itineraries between Peruvian departments using undirected weighted graphs, Hamiltonian cycles and exhaustive search. Each destination is a vertex and each available connection is an edge with independent distance, time and cost weights. The selected route visits each destination once and returns to its fixed origin while minimizing the selected metric.

The repository contains two independent implementations: the original JavaScript web application and the C++/CLI Windows Forms desktop application. Both implement the same academic TSP model. The desktop version passed independent native Windows validation, including functional UI checks and mathematical parity with the web.

### Features

- 24-department catalog with capital cities; 5–10 distinct destinations.
- Seeded automatic scenarios and manual weighted connections with symmetric CRUD, academic weight suggestions and outlier confirmation.
- Adjacency, distance, time and cost matrices; fixed origin and independent optimization metrics.
- Canonical exhaustive TSP, progress and cancellation; minimum missing-edge diagnosis, interactive repair, paged candidates and running minimum.
- Native graphical route playback with the approved web plane outline, leg-oriented heading, missing-edge stop, per-edge itinerary and explicit playback controls. The desktop layout adapts to normal and maximized windows and presents editable weights without reducing mathematical precision.
- Haversine distance (Earth radius 6371 km); academic estimated time and cost, not commercial routes or prices.

## Preview

| Web application | Windows desktop application |
|:---|:---|
| [Open the live demo](https://yeremyacuna.github.io/MathOs-Sky/) | [View installation and build instructions](#desktop-windows) |
| Plan routes, compare metrics and explore the animated itinerary in a browser. | Build the native C++/CLI Windows Forms application to use the same model with desktop controls and route playback. |

## Technologies

<div align="center">

| Desktop version | Web version |
|:---------------:|:------------------:|
| ![C++](https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white) | ![HTML5](https://img.shields.io/badge/HTML5-E34F26?style=for-the-badge&logo=html5&logoColor=white) |
| ![Windows Forms](https://img.shields.io/badge/Windows_Forms-0078D4?style=for-the-badge&logo=windows&logoColor=white) | ![CSS3](https://img.shields.io/badge/CSS3-1572B6?style=for-the-badge&logo=css3&logoColor=white) |
| ![Visual Studio](https://img.shields.io/badge/Visual_Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white) | ![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?style=for-the-badge&logo=javascript&logoColor=black) |

</div>

Desktop: C++/CLI, native C++ algorithms, Windows Forms, .NET Framework 4.7.2, Visual Studio x64. Web: HTML, CSS, JavaScript modules and a Web Worker. The independent parity validation used native MSVC, Python 3 and Node.js.

> The web version originates from the team's work at [SamuelR2107/MathOs-Sky](https://github.com/SamuelR2107/MathOs-Sky). Credit belongs to the entire Group 05; integration does not individually attribute other members' work.

---

## Development Team

<table align="center">
  <tr>
    <td align="center">
      <b>Yeremy</b><br>
      <sub><a href="https://github.com/yeremyacuna">@yeremyacuna</a></sub>
    </td>
    <td align="center">
      <b>Katia</b><br>
      <sub><a href="https://github.com/">@katia</a></sub>
    </td>
    <td align="center">
      <b>Melissa</b><br>
      <sub><a href="https://github.com/Melsy23">@Melsy23</a></sub>
    </td>
  </tr>
  <tr>
    <td align="center">
      <b>Salvador</b><br>
      <sub><a href="https://github.com/Salvarcc">@Salvarcc</a></sub>
    </td>
    <td align="center">
      <!-- Celda central -->
    </td>
    <td align="center">
      <b>Samuel</b><br>
      <sub><a href="https://github.com/SamuelR2107">@SamuelR2107</a></sub>
    </td>
  </tr>
</table>

---

## Repository Structure

```text
MathOs-Sky/
├── .github/          # GitHub workflows
├── .gitignore
├── MathOs-Sky.slnx
├── MathOs-Sky_Desktop/
│   ├── Forms/          # WinForms shell, planner, editor, calculation, playback, graph geometry
│   ├── Models/         # Graph and mathematical contracts
│   ├── Algorithms/     # Canonical routes, TSP, diagnosis and traces
│   ├── Services/       # Catalog, generation, weight policy, run state
│   ├── Resources/      # UPC asset and approved plane outline
│   ├── MathOs-Sky.vcxproj
│   ├── MathOs-Sky.vcxproj.filters
│   └── main.cpp        # Application entry point and explicit test mode
├── MathOs-Sky_Web/     # Approved web source, tests and original fixtures
├── tests/             # Native TestForm
├── docs/              # Published site and historical architecture
├── LICENSE            # MIT License
└── README.md
```

## Installation

### Web

Open the [published demo](https://yeremyacuna.github.io/MathOs-Sky/) or run locally with Node.js 22 or newer:

```bash
cd MathOs-Sky_Web
node scripts/servidor.js
```

Open `http://127.0.0.1:4173/MathOs-Sky/`. No runtime package installation is required. The original team demo is [here](https://samuelr2107.github.io/MathOs-Sky/). The published GitHub Pages copy is under `docs/`; the desktop update does not modify it.

### Desktop (Windows)

Install Visual Studio with Desktop development with C++, C++/CLI support for the selected toolset, Windows 10/11 SDK and the .NET Framework 4.7.2 developer/targeting pack. Clone the repository or download its source and open `MathOs-Sky.slnx` in a version that supports the solution format. Use x64 Debug and Release. The project uses toolset v145, validated with Visual Studio 2026 and MSBuild 18.7.8. From a Visual Studio Developer Command Prompt at the repository root, run:

```bat
msbuild MathOs-Sky_Desktop\MathOs-Sky.vcxproj /t:Rebuild /p:Configuration=Release /p:Platform=x64 /p:PlatformToolset=v145
```

Run the resulting executable after a successful build. Create a scenario, choose the origin/metric, edit pairs (or select matrix cells), calculate, explore candidates and use the route playback controls. `--test-form` launches the original internal test console instead of the main application.

## Tests and Verification

The web tests can be run with Node.js from the repository root:

```bash
cd MathOs-Sky_Web
node --test tests/*.test.js
```

For native verification, build the desktop application and launch its executable with `--test-form`. Select **Ejecutar todas** to execute the original C++ tests.

### Final desktop validation

The accepted desktop R5 source was independently tested on Windows using Visual Studio 2026 (v145), on December 27, 2026.

| Check | Result |
|---|---|
| Debug x64 and Release x64 rebuild | 0 errors, 0 warnings |
| Native TestForm | 112/112 passed |
| Web Node.js tests | 135/135 passed |
| Independent native parity | 16 fixtures; 181,620 candidate routes compared |
| Automatic scenario, 5 destinations | 12 canonical candidates, 1 valid; optimum 3140.48138421 km |
| Complete graph, 10 destinations | 181,440 valid routes; optimum 3435.90522806 km |
| Manual scenario with missing edges | No valid cycle; 5 recommended connections; invalid playback blocked |
| Desktop visual checks | Header complete in normal and maximized windows, editor resets correctly, plane follows the route |

The desktop application was tested in normal and maximized windows on the validation PC; this does not claim verification on every Windows device or DPI setting. Detailed development packages and independent logs are retained separately from the repository.

## Contributing

This is an academic Group 05 project. Use descriptive commits and pull requests for proposed improvements.

## License

The project source code is distributed under the [MIT License](LICENSE). University logos and other third-party marks remain subject to their respective owners' rights.

---

<div align="center">

**Developed by the MathOs-Sky team**

</div>
