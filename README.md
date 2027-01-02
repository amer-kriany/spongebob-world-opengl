# 🍍 SpongeBob World (OpenGL)

An interactive 3D underwater town inspired by Bikini Bottom, built with C++17 and modern OpenGL.
Computer Graphics course project, 2026-2027.

## What's inside
- ⚓ Harbor and sea: dock, crane, ships, drivable submarine, glowing manta ray
- 🏠 Neighborhood: pineapple house with interior, three houses, streets and cars
- 🍔 Sea restaurant and plaza
- 🎡 Amusement park and coral garden
- 🚀 Rocket launch on a sine wave path

## Features
Lighting with day/night, transparency, mirrors and water reflection, collision, sound, animations.

## Build and run
Needs CMake, a C++17 compiler and an internet connection for the first build.

```bash
cmake -B build
cmake --build build --config Release
./build/app                 # Linux
build\Release\app.exe       # Windows (Visual Studio)
```

## Controls
| Key | Action |
|-----|--------|
| Mouse, W A S D | Look and move |
| Shift | Faster |
| O | Orbit camera (W / S to zoom) |
| F | Doors, objects, submarine seat, rocket |
| E | Pineapple house actions, submarine hatch |
| Space / Ctrl | Submarine up / down |
| Q | Submarine drift |
| L | Submarine lights |
| N | Day / night |
| Esc | Exit |

## Team
| Member | Work |
|--------|------|
| Amer | Sea, rocket, 3D models |
| Mohammad | Garden and amusement park |
| Waseem | Pineapple house, roads, cars |
| Fadi | Restaurant and characters |
| Ahmad | Three houses |

## AI disclosure
Parts of the code and documentation were generated with the help of an AI assistant (Claude).