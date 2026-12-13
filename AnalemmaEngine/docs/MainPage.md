# Analemma Engine

## Overview

**Analemma Engine** is a custom 2D video game engine created using **SDL3**. It provides a foundation for developing 2D games with a modern Entity-Component-System (ECS) architecture.

## Key Features

### Core Architecture
- **ECS Framework**: Entity-Component-System architecture for flexible entity management and data-driven design
- **Sparse Sets**: Efficient component storage using sparse set data structures for optimal memory layout and cache performance
- **System Lifecycle**: Comprehensive system lifecycle hooks (OnStart, OnPreEvent, OnEvent, OnFixedUpdate, OnUpdate, OnRender, OnPostRender)
- **Signature-Based Filtering**: Automatic entity matching based on component signatures

### Default Systems and Components
- **Physics**: Box2D integration for 2D physics simulation with collision detection
- **Rendering**: Multi-layer rendering system with camera support
- **Input**: Keyboard and mouse input handling via SDL3
- **Audio**: SDL_mixer integration for sound and music playback
- **UI**: ImGui-based editor GUI with docking support
- **Transform**: 2D transform system with hierarchical parent-child relationships

### Editor
- **Visual Editor**: ImGui-based editor with multiple docking windows
- **Entity Inspector**: Browse and inspect entities organized by system
- **Property Editor**: Edit component properties in real-time
- **Layer Manager**: Manage and preview render layers
- **Control Bar**: Play/pause/stop game simulation controls

### Serialization
- **YAML and Binary Formats**: Editor builds use YAML; game release builds use binary serialization
- **Custom Serializers**: Extensible serialization framework for custom components
- **Scene Management**: Load, save, and switch between scenes

### Native Scripting
- **Game Modules**: Project C++ sources are built and loaded as native modules
- **Entity Scripts**: Attach registered `ScriptBase` subclasses through the `Script` component

## Architecture Overview

### Application Structure
The engine is organized into several key components:

```
AnalemmaEngine/
├── include/             # Public API headers
│   └── AnalemmaEngine/
│       ├── application/ # Application and manager interfaces
│       ├── core/        # Core ECS and type definitions
│       ├── components/  # Built-in components
│       ├── editor/      # Editor GUI interfaces
│       ├── factories/   # Component and system factories
│       ├── serializers/ # YAML and binary serializers
│       └── systems/     # Built-in systems
├── src/                 # Implementation files
│   ├── application/     # Application and manager implementations
│   ├── components/      # Built-in component implementations
│   ├── editor/          # Editor GUI implementation
│   ├── serializers/     # Serialization implementations
│   ├── systems/         # Built-in system implementations
│   └── unit_tests/      # Unit tests
└── docs/                # Documentation and Doxygen configuration
```

### Core Managers
- **EntityManager**: Handles entity creation, destruction, and lifecycle
- **ComponentManager**: Manages component registration and entity-component associations
- **SystemManager**: Registers, orders, and dispatches systems
- **ECSManager**: Coordinates between entity, component, and system managers
- **SceneManager**: Manages scene loading and switching
- **StateManager**: Controls application state (Playing, Paused, Stopped)
- **LoggingManager**: Application-wide logging with file and console output

### Component System
Components derive from `AE::Core::IComponent`, which provides naming and serialization
interfaces. Components can use `DirtyFlagBase` to track changes. Property drawing
is registered separately in the editor's `ComponentPropertyRenderers`; custom
components need an editor-side renderer to appear in the property window.

## Building the Engine

### Requirements
- CMake 3.18+ and Git
- C++20 compatible compiler
- Platform development libraries required by SDL3
- An internet connection to fetch dependencies

CMake fetches SDL3, SDL3_image, SDL3_mixer, SDL3_ttf, Box2D, yaml-cpp,
GLM, ImGui, and, for non-game-release builds, Catch2. The supplied presets
require CMake 3.21 or newer and Ninja.

### Build Instructions
```bash
# Configure the project
cmake -S . -B build

# Build the engine
cmake --build build --config Debug

# Run from the engine's build directory (Linux, single-configuration build)
cd build/AnalemmaEngine/src
./AnalemmaEngine
```

For multi-configuration generators, use the configuration-specific executable,
such as `Debug/AnalemmaEngine.exe` on Windows, from `build/AnalemmaEngine/src`.
The working directory is important for locating copied assets.

### Running Tests
```bash
ctest --test-dir build -C Debug --output-on-failure
```

Tests are built when `GAME_RELEASE_BUILD` is disabled.

## Getting Started

### Opening a Project
1. Start the engine and create or open a project in the editor.
2. Load a scene and use the editor's play controls.

The project's `Sources` list identifies native script files. When a project is
loaded, the editor builds its game module from those sources and loads it. See
`Example Project/scripts/` for working scripts.

### Creating a Native Script
```cpp
#include <AnalemmaEngine/application/game_module.hpp>

class ExampleScript : public AE::Core::ScriptBase {
public:
    void OnStart() override {
        // Initialize this entity's script.
    }
};

AE_REGISTER_SCRIPT_AS(ExampleScript, "ExampleScript")
```

Add the source file to the project's `Sources` list and set an entity's `Script`
component name to `ExampleScript`. Scripts can also implement `OnUpdate`,
`OnFixedUpdate`, `OnEvent`, and `OnDestroy`.

### Creating Custom Components
```cpp
#include <AnalemmaEngine/core/component.hpp>

class CustomComponent : public AE::Core::IComponent {
public:
    int value = 0;

    DEFINE_NAME("CustomComponent");

    void Serialize(AE::Core::ISerializationWriter &out) const override {
        out.Write("value", value);
    }
    void Deserialize(AE::Core::ISerializationReader &in) override {
        in.Read("value", value);
    }
};
```

Register custom components with the ECS manager. To load them from scenes, the
component factory must also know how to create them from serialized data.

### Creating Custom Systems
```cpp
#include <AnalemmaEngine/core/system.hpp>

class CustomSystem : public AE::Core::GameSystemBase<CustomComponent> {
public:
    DEFINE_NAME("CustomSystem");

    void OnUpdate() override {
        // Process matching entities in m_entities.
    }
};
```

Register systems with the ECS manager; see the default system factory for examples.

## Configuration

Editor builds read `config.yaml` from the working directory at startup. It
configures the startup project path, log directory, logging level, and console
logging. Missing configuration uses defaults.

Example `config.yaml`:
```yaml
Project:
  startup_path: ""
Logging:
  directory: "./logs"
  level: 1
  console: true
```

Logging levels are numeric: Debug = 0, Info = 1, Warning = 2, Error = 3,
and Fatal = 4.

## Documentation Structure

This documentation is organized as follows:

- **Classes**: Browse all ECS managers, components, and systems
- **Files**: View source files with Doxygen comments
- **Examples**: See the example project and scripts in `Example Project/`
- **Related Pages**: Access additional guides and reference material

## Development Workflow

### Code Style
- Follow modern C++20 practices
- Use clang-format for consistent formatting
- Include comprehensive Doxygen comments
- Write unit tests for new functionality

### Tasks
- Generate documentation: Run the "Generate Doxygen Documentation" task
- Run tests: Execute `ctest --test-dir build --output-on-failure` from the repository root

## Performance Considerations

- **Sparse Sets**: Provides cache-friendly component storage
- **Signature Filtering**: Minimizes entity iteration within systems
- **Fixed Timestep Physics**: Runs physics updates at a fixed interval
- **Layer-Based Rendering**: Supports ordered rendering across layers

## Contributing

When contributing to Analemma Engine:
1. Maintain the ECS architecture principles
2. Add Doxygen comments to all public APIs
3. Include unit tests for new features
4. Follow the established code style
5. Update documentation as needed

## License

The repository README identifies the project license as MIT.

## Contact & Support

For questions, issues, or contributions, please refer to the project repository and documentation.

