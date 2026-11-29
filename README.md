# 🚆 THE LAST TRAIN — Console Simulation Engine

A deterministic, modular C++17 console-based text adventure simulation built using procedural programming principles (plain C-style arrays, `char` arrays, modular headers/sources, and file-driven state management—without OOP classes or STL containers).

---

## 📋 Overview
Trapped inside a multi-floor transit terminal before the final departure, the player must navigate a 5-floor, 4-room-per-floor building, manage finite **Energy** and **Time** resources, uncover a 3-digit security passcode, rescue an injured passenger, secure a stranded cat, and reach the boarding platform with the **Train Key** to depart on time.

---

## 🗂️ Repository Structure

```text
.
├── include/                  # Modular header files & shared constants
│   ├── config.h              # Grid dimensions, resource caps, file paths
│   ├── state.h               # Core simulation state structures & globals
│   ├── level.h               # Building layout & initial state parser declarations
│   ├── simulator.h           # Main simulation loop & command processor
│   ├── physics.h             # Movement validation, energy & time cost logic
│   ├── switches.h            # Lift activation, doors, clues & puzzle handlers
│   ├── logger.h              # Save/load & game summary report generation
│   ├── util.h                # C-string parsing & validation helpers
│   └── viewer_iface.h        # ASCII map, dashboard & room renderer
├── src/
│   └── core/                 # Core C++17 procedural source implementations
│       ├── main_core.cpp
│       ├── level.cpp
│       ├── simulator.cpp
│       ├── physics.cpp
│       ├── switches.cpp
│       ├── logger.cpp
│       ├── util.cpp
│       └── viewer_iface_core.cpp
├── data/                     # Input configuration files
│   ├── building.txt          # Floor/room connectivity, lifts, staircases, locks
│   └── initial-state.txt     # Starting resources, items, entities & clues
├── docs/                     # Architecture diagrams, flowcharts & UI screenshots
├── out/                      # Generated save files & completed run summaries
│   ├── savegame.txt
│   └── game_summary.txt
└── README.md
```

---

## ⚙️ Build & Run Instructions

### Prerequisites
- A C++17 compatible compiler (`g++` or `clang++`)

### Compilation
Run the following command from the repository root directory:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/core/*.cpp -o last_train
```

### Execution
- **Linux / macOS:**
  ```bash
  ./last_train
  ```
- **Windows:**
  ```bash
  last_train.exe
  ```

---

## 🎮 Gameplay & Commands

1. **Initialize Simulation:** Enter a starting room coordinate (e.g., `F1-R1`) at the `start>` prompt (or type `load` to resume from `./out/savegame.txt`).
2. **Core Commands:**
   - `move Fx-Ry` — Move to an adjacent connected room, staircase, or lift stop (e.g., `move F1-R2`)
   - `inspect` — Search the current room for hidden security passcode digits
   - `collect <item>` — Pick up items (`key`, `pack`, `toolkit`, `fuse`, `pass`, `kit`, `card`, `carrier`, `token`, `trainkey`)
   - `use <item>` — Interact with fixtures (`use fuse`, `use kit`, `use carrier`, `use trainkey`)
   - `unlock <code>` — Unlock the secured cabinet in `F5-R1` using the 3-digit passcode
   - `save` — Save current progress to `./out/savegame.txt`
   - `help` — Display available commands
   - `quit` — Exit simulation and write `./out/game_summary.txt`

---

## 🏗️ Key Features
- **Live ASCII Building Map:** Dynamically updates every turn to highlight the player's current floor and room (`*Fx-Ry*`) alongside lifts (`L1`, `L2`) and staircases (`S2`, `S3`).
- **Deterministic Execution:** Identical command sequences always produce identical state transitions, scores (up to **520/520**), and summary reports.
- **Persistent File I/O:** Loads building topology from `./data/` and exports structured save states and end-of-run analytics to `./out/`.
