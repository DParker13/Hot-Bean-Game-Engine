/**
 * @file application.cpp
 * @author Daniel Parker (DParker13)
 * @brief Main entry point of the application.
 * Initializes SDL, creates the window and renderer, and manages the main game loop.
 * @version 0.1
 * @date 2025-02-18
 *
 * @copyright Copyright (c) 2025
 */

#include <iostream>

#include <AnalemmaEngine/application/application.hpp>
#include <AnalemmaEngine/editor/editor_gui.hpp>
#include <AnalemmaEngine/editor/noop_editor_gui.hpp>

namespace AE::Application {
    using namespace Core;
    using namespace Managers;
    using namespace Listeners;
    using namespace Factories;

    Application::Application(std::unique_ptr<ComponentFactoryBase> component_factory,
                             std::unique_ptr<ISystemFactory> system_factory)
        : m_component_factory(std::move(component_factory)), m_system_factory(std::move(system_factory)) {

        // Setup singleton instance
        s_instance = this;

        m_serialization_manager = std::make_unique<SerializationManager>();

#if !GAME_RELEASE_BUILD
        int config_load_result = LoadConfig();
#endif

        // Setup logging first to capture any application initialization errors
        // TODO: Initialize logging manager sooner, but queue the logs until a directory is available
        m_logging_manager = std::make_unique<LoggingManager>(g_config.GetLogDirectory(), g_config.GetLoggingLevel(),
                                                             g_config.GetLogToConsole());

#if !GAME_RELEASE_BUILD
        if (config_load_result != 0) {
            LOG_CORE(LoggingType::Warning, "Failed to load config file, using defaults.");
        }
#endif

        SetupRendererAndWindow();

        // Initialize application parts and layers
        InitEditor();
        InitManagers();
        InitSDL();
        InitSDLTTF();
        InitSDLMixer();

        // Register component listeners for OnComponentAdded and OnComponentRemoved events
        RegisterComponentListeners();

#if GAME_RELEASE_BUILD
        // The game module should be in the same location as the executable.
        if (GetModuleManager().LoadModule("./game_module")) {
            auto &scene_manager = GetSceneManager();
            scene_manager.RegisterAllScenesInDirectory("./scenes");

            if (!scene_manager.m_scenes.empty()) {
                scene_manager.LoadScene(scene_manager.m_scenes.begin()->second);
            }
            else {
                LOG_CORE(LoggingType::Warning, "No scenes registered in the directory.");
            }
        }
        else {
            LOG_CORE(LoggingType::Error, "Failed to load game module.");
        }
#else
        m_editor_gui->OnApplicationReady();
#endif
    }

    Application::~Application() {
        // Ensure scenes/systems are destroyed before SDL subsystems are torn down.
        // TODO: In editor mode, this should ask the user if they want to save the current scene before quitting.
        if (m_scene_manager && GetSceneManager().GetCurrentScene()) {
            GetSceneManager().UnloadScene();
        }

        // Unload the game module while the scene/ECS managers are still alive so
        // module-owned objects (scripts, scenes) can be destroyed safely.
        if (m_module_manager) {
            m_module_manager->UnloadModule();
        }

        m_scene_manager.reset();
        m_state_manager.reset();
        m_component_factory.reset();
        m_ecs_manager.reset();
        m_event_manager.reset();
        m_audio_manager.reset();
        m_transform_manager.reset();
        m_camera_manager.reset();
        m_render_manager.reset();
        m_input_event_manager.reset();
        m_module_manager.reset();
        m_editor_gui.reset();
        m_serialization_manager.reset();
        m_system_factory.reset();

        CleanUpSDL();
        s_instance = nullptr;
    }

    void Application::SetupRendererAndWindow() {
        // Create new window surface
        if (m_window == nullptr) {
            SDL_CreateWindowAndRenderer("Analemma Engine", 1280, 720, SDL_WINDOW_RESIZABLE, &m_window, &m_renderer);

            // Check if window creation was successful
            if (m_window == nullptr) {
                LOG_CORE(LoggingType::Fatal, std::string("Window could not be created! SDL_Error: ") + SDL_GetError());
                exit(-1);
            }

            if (m_renderer == nullptr) {
                LOG_CORE(LoggingType::Fatal,
                         std::string("Renderer could not be created! SDL_Error: ") + SDL_GetError());
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Failed to create renderer", m_window);
                exit(-1);
            }
        }

        // Initialize renderer settings
        SDL_SetRenderDrawColor(m_renderer, 0xFF, 0xFF, 0xFF, 0xFF);
        SDL_SetRenderDrawBlendMode(m_renderer, SDL_BLENDMODE_BLEND);

        // Clear the renderer to prepare for the next frame
        SDL_RenderClear(m_renderer);
    }

    void Application::InitManagers() {
        m_ecs_manager = std::make_shared<ECSManager>(m_logging_manager);

        // Module manager must exist before systems register (ScriptSystem hooks into module unload)
        m_module_manager = std::make_unique<ModuleManager>();

        // Setup component and system factories
        m_component_factory->SetECSManager(m_ecs_manager);
        m_component_factory->RegisterComponents();
        m_system_factory->RegisterSystems();

        m_input_event_manager = std::make_unique<InputEventManager>();
        m_scene_manager = std::make_unique<SceneManager>();
        m_state_manager = std::make_unique<StateManager>();
        m_camera_manager = std::make_unique<CameraManager>();
        m_render_manager = std::make_unique<RenderManager>();
        m_transform_manager = std::make_unique<TransformManager>();
        m_event_manager = std::make_unique<EventManager>();
    }

    void Application::InitSDL() {
        // Initialize SDL
        if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
            LOG_CORE(LoggingType::Fatal, std::string("SDL could not initialize! SDL_Error: ") + SDL_GetError());
            exit(-1);
        }
    }

    void Application::InitSDLTTF() {
        // Initialize TTF
        if (!TTF_Init()) {
            LOG_CORE(LoggingType::Fatal, std::string("TTF could not be initialized! SDL_Error: ") + SDL_GetError());
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Failed to initialize SDL TTF", m_window);
            exit(-1);
        }
    }

    // Unused: SDL_Image initialization
    // void Application::InitSDLImage() {
    //     // Initialize Image
    //     if (!IMG_Init()) {
    //         LOG_CORE(LoggingType::Fatal, std::string("Image could not be initialized! SDL_Error: ") +
    //         SDL_GetError()); SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Failed to initialize SDL
    //         Image", m_window); exit(-1);
    //     }
    // }

    void Application::InitSDLMixer() {
        if (!MIX_Init()) {
            LOG_CORE(LoggingType::Fatal,
                     std::string("Audio mixer could not be initialized! SDL_Error: ") + SDL_GetError());
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Failed to initialize SDL Mixer", m_window);
            exit(-1);
        }
        // else if(MIX_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) == -1) {
        //     LOG_CORE(LoggingType::Fatal, std::string("Audio device could not be opened! SDL_Error: ") +
        //     SDL_GetError()); SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "SDL Mixer Error", "Failed to open audio
        //     device", m_window); exit(-1);
        // }
    }

    /// @brief Registers component listeners with the ECS manager.
    void Application::RegisterComponentListeners() {
        GetECSManager().RegisterComponentListener(&GetRenderManager());
        GetECSManager().RegisterComponentListener(&GetTransformManager());
    }

    /// @brief Initializes the editor GUI for the application.
    void Application::InitEditor() {
#if GAME_RELEASE_BUILD
        m_editor_gui = std::make_unique<Editor::NoopEditorGUI>();
#else
        m_editor_gui = std::make_unique<Editor::EditorGUI>();
        GetLoggingManager().RegisterLogListener(m_editor_gui.get());
        m_editor_gui->InitEditorGUI();
#endif
    }

    /// @brief Gets the singleton instance of the application.
    /// @return A reference to the application instance.
    Application &Application::GetInstance() {
        if (!s_instance) {
            std::cout << "Application::GetInstance() was called before the application was instantiated properly!"
                      << std::endl;
        }

        return *s_instance;
    }

    /// @brief Logs a message using the application's logging manager.
    /// @param type The logging type (e.g., Info, Warning, Error, Fatal).
    /// @param message The message to log.
    /// @param file The source file where the log was generated.
    /// @param line The line number in the source file.
    /// @param function The function name where the log was generated.
    void Application::Log(LoggingType type, std::string_view message, const char *file, int line,
                          const char *function) {
        if (m_logging_manager) {
            GetLoggingManager().Log(type, message, file, line, function);
        }
        else {
            std::cout << "Logging Manager has not been initialized yet!" << std::endl;
        }
    }

    /// @brief Sets the logging level for the application.
    /// @param level The logging level to set.
    void Application::SetLoggingLevel(LoggingType level) {
        g_config.SetLoggingLevel(level);
        GetLoggingManager().SetLoggingLevel(level);
    }

    /// @brief Sets the directory where log files will be stored.
    /// @param log_directory The path to the log directory.
    void Application::SetLogDirectory(std::filesystem::path log_directory) {
        g_config.SetLogDirectory(log_directory);
        GetLoggingManager().SetLogDirectory(log_directory);
    }

    /// @brief Loads the application configuration from the config file.
    /// @return 0 if the configuration was successfully loaded, -1 otherwise.
    int Application::LoadConfig() {
        try {
            std::shared_ptr<ISerializer> serializer = GetSerializationManager().GetSerializer("BasicSerializer");
            if (serializer->FileExists(CONFIG_DIRECTORY / CONFIG_NAME)) {
                serializer->Deserialize(CONFIG_DIRECTORY / CONFIG_NAME, g_config);
            }
            else {
                return -1;
            }
            return 0;
        } catch (...) {
            return -1;
        }
    }

    /// @brief Starts the main application loop.
    /// @details This method handles the main game loop, including event processing, scene management, and rendering.
    void Application::Start() {
        // If using NoopEditorGUI, automatically start in Playing state
        if (m_is_release_build) {
            GetStateManager().QueueStateChange(ApplicationState::Playing);
        }

        while (!m_quit) {
            GetStateManager().UpdateGameLoopState();

            // Check if the application has just transitioned from Playing to Stopped state
            if (GetStateManager().IsState(ApplicationState::Stopped) &&
                GetStateManager().GetPreviousState() == ApplicationState::Playing) {
                std::shared_ptr<Scene> current_scene = GetSceneManager().GetCurrentScene();
                if (!current_scene) {
                    LOG(LoggingType::Warning, "No current scene to reload.");
                }
                else {
                    // Clear the current scene pointer so LoadScene performs a full reload
                    GetSceneManager().UnloadScene();
                    GetSceneManager().LoadScene(current_scene);
                }
            }

            // Check if the application has just transitioned from Stopped to Playing state
            if (GetStateManager().IsState(ApplicationState::Playing) &&
                GetStateManager().GetPreviousState() == ApplicationState::Stopped) {
                std::shared_ptr<Scene> current_scene = GetSceneManager().GetCurrentScene();
                if (!current_scene) {
                    LOG(LoggingType::Warning, "No current scene to reload.");
                }
                else {
                    // Clear the current scene pointer so LoadScene performs a full reload
                    GetSceneManager().UnloadScene();
                    GetSceneManager().LoadScene(current_scene);
                }

                OnStart();
            }

            UpdateDeltaTime();
            UpdateDeltaTimeHiRes();

            EventLoop();

            // Clear the renderer and prepare for the next frame
            SDL_SetRenderTarget(m_renderer, nullptr);
            SDL_SetRenderDrawColor(m_renderer, 0, 0, 0, 255);
            SDL_RenderClear(m_renderer);

            OnUpdate();
            OnRender();

            // Present the next frame
            SDL_RenderPresent(m_renderer);

            // Clean up after rendering
            OnPostRender();
        }
    }

    void Application::EventLoop() {
        OnPreEvent();

        // Polls for events
        while (SDL_PollEvent(&event)) {
            // Application level events are handled here. Each system can handle their own events through the OnEvent
            // method
            if (event.type == SDL_EVENT_QUIT) {
                m_quit = true;
            }
            else if (event.type == SDL_EVENT_WINDOW_RESIZED) {
                // Call system OnWindowResize methods
                OnWindowResize(event);
            }
            else {
                OnEvent(event);
            }
            switch (event.type) {
            case SDL_EVENT_RENDER_DEVICE_LOST:
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "DEVICE LOST!", "SDL_EVENT_RENDER_DEVICE_LOST",
                                         m_window);
                break;
            case SDL_EVENT_RENDER_DEVICE_RESET:
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "DEVICE RESET!", "SDL_EVENT_RENDER_DEVICE_RESET",
                                         m_window);
                break;
            case SDL_EVENT_RENDER_TARGETS_RESET:
                SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "TARGETS RESET!", "SDL_EVENT_RENDER_TARGETS_RESET",
                                         m_window);
                break;
            }
        }
    }

    void Application::CleanUpSDL() {
        SDL_DestroyRenderer(m_renderer);
        SDL_DestroyWindow(m_window);

        // TTF
        TTF_Quit();

        // Audio
        MIX_Quit();

        // Image
        // IMG_Quit();

        // SDL
        SDL_Quit();
    }

    void Application::UpdateDeltaTime() {
        Uint64 current_time = SDL_GetTicks();
        m_delta_time = static_cast<float>(current_time - m_previous_frame_time) / 1000.0f;

        // Cap delta time
        if (m_delta_time > 0.25f) {
            m_delta_time = 0.25f;
        }

        m_previous_frame_time = current_time;
    }

    void Application::UpdateDeltaTimeHiRes() {
        double current_time = GetHiResTime();
        m_delta_time_hi_res = current_time - m_previous_frame_time_hi_res;

        // Cap frame time to avoid spiral of death
        if (m_delta_time_hi_res > 0.25)
            m_delta_time_hi_res = 0.25;

        m_previous_frame_time_hi_res = current_time;
    }

    void Application::PhysicsLoop() {
        m_accumulator += GetDeltaTimeHiRes();

        // Fixed timestep loop
        while (m_accumulator >= m_fixed_time_step) {
            // m_previousState = m_currentState;
            //  Advance your simulation here (e.g., physics, ECS fixed update)
            GetECSManager().IterateSystems(GameLoopState::OnFixedUpdate);
            m_physics_sim_time += m_fixed_time_step; // Advance simulation time tracker
            m_accumulator -= m_fixed_time_step;
        }

        // Interpolation factor
        // double alpha = m_accumulator / m_fixed_time_step;

        // Interpolate state for rendering (customize as needed)
        // State renderState = m_currentState * alpha + m_previousState * (1.0 - alpha);
    }

    void Application::OnStart() { GetECSManager().IterateSystems(GameLoopState::OnStart); }

    void Application::OnPreEvent() {
        if (GetStateManager().IsState(ApplicationState::Playing)) {
            GetECSManager().IterateSystems(GameLoopState::OnPreEvent);
        }
    }

    void Application::OnEvent(SDL_Event &event) {
        m_input_event_manager->OnEvent(event);

        // Call system OnEvent methods
        if (GetStateManager().IsState(ApplicationState::Playing)) {
            GetECSManager().IterateSystems(event, GameLoopState::OnEvent);
        }

        m_editor_gui->OnEvent(event);
    }

    void Application::OnWindowResize(SDL_Event &event) {
        GetECSManager().IterateSystems(event, GameLoopState::OnWindowResize);

        GetRenderManager().OnWindowResize(event);
        m_editor_gui->OnWindowResize(event);
    }

    void Application::OnUpdate() {
        GetTransformManager().OnUpdate();

        if (GetStateManager().IsState(ApplicationState::Playing)) {
            PhysicsLoop();
            GetECSManager().IterateSystems(GameLoopState::OnUpdate);
        }
        else {
            m_editor_gui->OnUpdate();
        }

        m_input_event_manager->OnUpdate();
    }

    void Application::OnRender() {
        GetECSManager().IterateSystems(GameLoopState::OnRender);

        GetRenderManager().OnRender();
        m_editor_gui->OnRender();
    }

    void Application::OnPostRender() {
        GetECSManager().IterateSystems(GameLoopState::OnPostRender);

        GetRenderManager().OnPostRender();

        // Dispatch all queued events at the end of the frame
        GetEventManager().DispatchAll();
    }
} // namespace AE::Application