/**
 * @file module_builder.hpp
 * @author Daniel Parker (DParker13)
 * @brief Builds a project's game module from the source files listed in the project file.
 * @version 0.1
 * @date 2026-10-31
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <AnalemmaEngine/core/project.hpp>

namespace AE::Editor::Managers {
    /**
     * @brief Compiles a project's game module at runtime.
     *
     * Generates a CMake project under "<project>/.ae/module_build" from the "Sources"
     * listed in the project file, using the module SDK file produced by the engine build
     * (include paths + ae_add_game_module helper). The module is only rebuilt when a
     * source file is newer than the existing module or the source list changed.
     */
    class ModuleBuilder {
    public:
        /**
         * @brief Build the project's game module from its listed sources (if out of date).
         * @param project Project whose "Sources" and "module" entries describe the build.
         * @return true if the module is up to date or was built successfully.
         */
        static bool BuildModule(const Core::Project &project);
    };
} // namespace AE::Editor::Managers
