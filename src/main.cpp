#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_set>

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
          std::cout << commands[i] << (i == commands.size() - 1 ? "" : " ");
        }
        std::cout << std::endl;
      } else if (commands.size() > 1 && commands[0] == "type") {
        if (builtins.contains(commands[1])) {
          std::cout << commands[1] << " is a shell builtin" << '\n';
        } else {
          std::cerr << commands[1] << ": not found" << '\n';
        }
      }
      else {
        std::cerr << commands[0] << ": command not found" << '\n';
      }
    }
  }
}
