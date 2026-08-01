# CyberSerpent 🐍⚡

**CyberSerpent** is a modern, visually stunning 2D GUI Neon Snake Arcade game built in **C++17** using **SFML 2.6+**. Featuring vibrant glowing cyberpunk aesthetics, smooth sub-pixel delta-time movement, explosive particle effects, dynamic power-ups, an in-memory procedural audio synthesizer, and high-score persistence.

---

## 🌟 Key Features

- **Cyberpunk / Neon Aesthetics:** Layered glowing shapes and additive blending (`sf::BlendAdd`) deliver intense arcade visuals.
- **Smooth 60 FPS Interpolation:** Sub-pixel movement interpolation guarantees silky motion without rigid step jumps.
- **5 Power-Up & Food Types:**
  - 💖 **Normal Food (Magenta):** Standard food (+10 pts, grows snake).
  - ⚡ **Speed Boost (Electric Yellow):** Temporary +40% speed boost.
  - 💎 **Double Points (Radiant Violet):** Grants 2x score multiplier.
  - 🧪 **Shrink (Emerald Cyber):** Instantly reduces snake length by 2 segments.
  - 🛡️ **Shield (Aqua Cyan):** Protects the snake from one fatal wall or self collision.
- **Dynamic Combo & Multiplier System:** Eat foods in quick succession to ramp up score multipliers up to **8x**.
- **Procedural Sound Synthesizer:** In-memory audio wave synthesis (sine, square, and noise waves) generates SFX on the fly with zero external sound file dependencies.
- **High Score Persistence:** Automatically saves and loads local top scores (`highscore.txt`).
- **Complete Game Loop & States:** Main Menu, Active Gameplay, Pause overlay, and Game Over screen.

---

## 🎮 Controls

| Action | Control Keys |
| :--- | :--- |
| **Move Snake** | `W`, `A`, `S`, `D` or `Arrow Keys` |
| **Pause / Resume** | `P` or `Space` |
| **Restart Game** | `R` or `Enter` (Game Over screen) |
| **Main Menu** | `M` |
| **Quit Game** | `ESC` |

---

## 🛠️ Build & Installation Guidelines

### Prerequisites
- **C++17 Compiler** (GCC 8+, Clang 7+, or MSVC 2019+)
- **CMake 3.16+**
- **SFML 2.6+** *(Note: If SFML is not installed locally on your system, CMake will automatically download and configure SFML via `FetchContent`)*

---

### 🪟 Building on Windows

#### Option 1: Visual Studio / MSVC
```bash
# Generate build configuration
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build executable
cmake --build build --config Release

# Run game
./build/Release/CyberSerpent.exe
```

#### Option 2: MinGW / GCC
```bash
cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/CyberSerpent.exe
```

---

### 🐧 Building on Linux (Ubuntu / Debian / Fedora / Arch)

1. **Install Build Tools & SFML Dependencies:**
   ```bash
   # Ubuntu / Debian
   sudo apt update
   sudo apt install build-essential cmake libsfml-dev libx11-dev libxrandr-dev libopenal-dev libgl1-mesa-dev

   # Fedora
   sudo dnf install gcc-c++ cmake SFML-devel libX11-devel libXrandr-devel openal-soft-devel mesa-libGL-devel

   # Arch Linux
   sudo pacman -S base-devel cmake sfml
   ```

2. **Compile and Run:**
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ./build/CyberSerpent
   ```

---

### 🍎 Building on macOS

1. **Install SFML via Homebrew:**
   ```bash
   brew install sfml cmake
   ```

2. **Compile and Run:**
   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build
   ./build/CyberSerpent
   ```

---

## 📂 Project Architecture

```
CyberSerpent/
├── CMakeLists.txt         # Automated CMake configuration & SFML fetcher
├── main.cpp               # Entry point
├── Game.h / .cpp          # Core engine, windowing, state machine & rendering
├── Snake.h / .cpp         # Snake movement, sub-pixel lerp, growth & shield logic
├── Food.h / .cpp          # Food entities, power-ups, pulse animations & timers
├── ParticleSystem.h / .cpp# Neon particle bursts, ambient dust & death explosions
├── SoundManager.h / .cpp  # Procedural PCM audio synthesizer
└── README.md              # Project documentation
```

---

## 📜 License

Distributed under the MIT License. Feel free to modify and build upon CyberSerpent!
