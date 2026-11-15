/**
 * @file command_runner.cpp
 * @author Daniel Parker (DParker13)
 * @brief Shared helpers for running external commands with live log output.
 * @version 0.1
 * @date 2026-10-31
 *
 * @copyright Copyright (c) 2026
 */

#include "command_runner.hpp"

#include <HotBeanEngine/application/application.hpp>

#include <cstdio>

#ifdef _WIN32
    #include <windows.h>
#endif

namespace HBE::Editor::Managers {
    std::string EscapeForDoubleQuotedShellArg(std::string value) {
        std::string escaped;
        escaped.reserve(value.size());

        for (const char ch : value) {
            if (ch == '\\' || ch == '"' || ch == '$' || ch == '`') {
                escaped.push_back('\\');
            }
            escaped.push_back(ch);
        }

        return escaped;
    }

    int RunCommandWithLiveOutput(const std::filesystem::path &working_directory, const std::string &command,
                                 const std::string &phase) {
        const std::string shell_command = "cd \"" + EscapeForDoubleQuotedShellArg(working_directory.string()) +
                                          "\" && " + command + " 2>&1";

        LOG(Core::LoggingType::INFO, phase + " started: " + command);

#ifdef _WIN32
        FILE *pipe = _popen(shell_command.c_str(), "r");
#else
        FILE *pipe = popen(shell_command.c_str(), "r");
#endif
        if (!pipe) {
            LOG(Core::LoggingType::ERROR, phase + " failed to start.");
            return -1;
        }

        char buffer[512];
        while (std::fgets(buffer, sizeof(buffer), pipe)) {
            std::string line(buffer);
            if (!line.empty() && line.back() == '\n') {
                line.pop_back();
            }
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (!line.empty()) {
                LOG(Core::LoggingType::INFO, phase + ": " + line);
            }
        }

#ifdef _WIN32
        int exit_code = _pclose(pipe);
#else
        int exit_code = pclose(pipe);
#endif

        if (exit_code != 0) {
            LOG(Core::LoggingType::ERROR, phase + " finished with exit status: " + std::to_string(exit_code));
        }

        return exit_code;
    }
} // namespace HBE::Editor::Managers
