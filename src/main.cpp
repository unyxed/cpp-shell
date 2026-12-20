#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/types.h>
#include <vector>
#include <unordered_set>
#include <filesystem>
#include <optional>
#include <unistd.h>
#include <sys/wait.h>

namespace fs = std::filesystem;

bool is_executable(std::string cmd) {
  if (!fs::is_regular_file(cmd)) return false;
  if (access(cmd.c_str(), X_OK) == 0) return true;
  return false;
}

std::optional<fs::path> find_in_path(std::string_view cmd)  {

  const auto path_env = std::getenv("PATH");
  if (!path_env) return std::nullopt;

  std::istringstream path_stream(path_env);
  std::string dir;
  while (std::getline(path_stream, dir, ':')) {
    if (dir.empty()) continue;

    fs::path abs_cmd = fs::absolute(dir) / cmd;
    if (is_executable(abs_cmd)) return abs_cmd;
  }

  return std::nullopt;
}

void print_working_directory() {
  fs::path cwd = fs::current_path();
  std::cout << cwd.c_str() << '\n';
}

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  std::string input_line;

  std::unordered_set<std::string> builtins { "exit", "echo", "type", "pwd" };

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

      else if (commands[0] == "pwd") {
        print_working_directory();
      }

      else if (std::optional<fs::path> cmd_path = find_in_path(commands[0]); cmd_path != std::nullopt) {
        pid_t child = fork();
        if (child == 0) { 
          // for the child process only
          std::vector<char*> args;
          for (auto& arg: commands) {
            args.push_back(arg.data());
          }
          args.push_back(nullptr);
          execv(cmd_path->c_str(), args.data());
        } else if (child > 0) {
          waitpid(child, nullptr, 0);
        } else {
          // fork() failed (child == -1)
          std::cerr << "fork failed\n";
        }
      }

      // handle "unknown" commands
      else {
        std::cerr << commands[0] << ": command not found" << '\n';
      }
    }
  }
}
