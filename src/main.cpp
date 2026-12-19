#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <filesystem>
#include <optional>
#include <unistd.h>

namespace fs = std::filesystem;

std::optional<fs::path> find_in_path(std::string_view cmd)  {

  const auto path_env = std::getenv("PATH");
  if (!path_env) return std::nullopt;

  std::istringstream path_stream(path_env);
  std::string dir;
  while (std::getline(path_stream, dir, ':')) {
    if (dir.empty()) continue;

    fs::path abs_cmd = fs::absolute(dir) / cmd;
    if (!fs::is_regular_file(abs_cmd)) continue;
    if (access(abs_cmd.c_str(), X_OK) == 0) {
      return abs_cmd;
    }
  }

  return std::nullopt;
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string input_line;

  std::unordered_set<std::string> builtins { "exit", "echo", "type" };

  while(true) {
    std::vector<std::string> commands;
    std::cout << "$ ";
    std::getline(std::cin, input_line);
    std::istringstream ss(input_line);
    std::string cmd;
    while (ss >> cmd) {
      commands.push_back(cmd);
    }

    if (!commands.empty()) {
      // handle "exit" built-in
      if (commands.size() == 1 && commands[0] == "exit") return 0;

      // handle "echo" built-in
      else if (commands[0] == "echo") {
        for (std::size_t i{1}; i < commands.size(); ++i) {
          std::cout << commands[i] << (i == commands.size() - 1 ? '\n' : ' ');
        }
      }

      // handle "type" built-in
      else if (commands[0] == "type") {
        if (commands.size() < 2) {
          std::cerr << "insufficient arguments" << '\n';
          return 0;
        }

        if (builtins.contains(commands[1])) {
          std::cout << commands[1] << " is a shell builtin" << '\n';
        } else if (std::optional<fs::path> cmd_path = find_in_path(commands[1]); cmd_path != std::nullopt) {
          std::cout << commands[1] << " is " << cmd_path->c_str() << '\n';
        } else {
          std::cerr << commands[1] << ": not found" << '\n';
        }
      }

      // handle "unknown" commands
      else {
        std::cerr << commands[0] << ": command not found" << '\n';
      }
    }
  }
}
