# Analemma Engine

A 2D video game engine built using C++ and SDL2.

The Analemma Engine is a personal project I've been working on to teach myself C++. This project is aimed at creating a lightweight and flexible game engine for 2D games. The engine is designed to be easy to use and extend, with a focus on performance and compatibility.

## Features

- Entity-component-system architecture
- 2D rendering, input, audio, and Box2D physics
- Scene and project management with YAML serialization
- ImGui editor with entity, property, scene, and console windows
- Native game modules for project scripts

## Build and run

### Requirements

- C++20 compiler and CMake 3.18 or newer
- Git and an internet connection to fetch dependencies
- Platform development libraries required by SDL3

CMake fetches SDL3, SDL3_image, SDL3_mixer, SDL3_ttf, Box2D, yaml-cpp,
GLM, ImGui, and Catch2. The provided presets require CMake 3.21 or newer
and Ninja.

### Build

```bash
git clone https://github.com/DParker13/Hot-Bean-Game-Engine.git
cd Hot-Bean-Game-Engine
cmake -S . -B build
cmake --build build --config Debug
```

Alternatively, use `cmake --preset debug` and `cmake --build --preset debug`
with Ninja. The `release` preset configures a game release build.

### Run

Run from the build's `AnalemmaEngine/src` directory so the engine can find its
copied assets. For a single-configuration build on Linux:

```bash
cd build/AnalemmaEngine/src
./AnalemmaEngine
```

With the Visual Studio generator on Windows, run `Debug\AnalemmaEngine.exe`
from `build\AnalemmaEngine\src`. Use the corresponding configuration directory
if you built a different configuration.

Create or open a project in the editor. An example project is provided in
`Example Project/`; its YAML `Project.directory` must point to the example
project directory on your machine.

### Tests

For a non-game-release build, run:

```bash
ctest --test-dir build -C Debug --output-on-failure
```

## Configuration and logging

The engine reads `config.yaml` from its working directory. Configuration includes
the startup project path, log directory, log level, and console logging.
`AE::Core::LoggingType` provides `Debug`, `Info`, `Warning`, `Error`, and
`Fatal` levels; their stored numeric values range from 0 to 4, respectively.

## License

The Analemma Engine is licensed under the MIT License.

## Contributing

Contributions are welcome! Fork the repository and submit a pull request.
