/**
 * @file command_runner.hpp
 * @author Daniel Parker (DParker13)
 * @brief Shared helpers for running external commands with live log output.
 * @version 0.1
 * @date 2026-10-31
 *
 * @copyright Copyright (c) 2026
 */

#pragma once

#include <filesystem>
#include <string>

namespace HBE::Editor::Managers {
    /// @brief Escape a string for safe interpolation inside double quotes in a shell command.
    std::string EscapeForDoubleQuotedShellArg(std::string value);

    /**
     * @brief Run a shell command in a working directory, logging each output line.
     * @param working_directory Directory to run the command in.
     * @param command The command to run.
     * @param phase Label prefixed to every log line (e.g. "Module build").
     * @return The command's exit status (0 on success).
     */
    int RunCommandWithLiveOutput(const std::filesystem::path &working_directory, const std::string &command,
                                 const std::string &phase);
} // namespace HBE::Editor::Managers
