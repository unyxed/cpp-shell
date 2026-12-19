#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
  // Flush after every std::cout / std:cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  const char delim = ' ';
  std::string input_line;

  while(true) {
    std::vector<std::string> commands;
    std::cout << "$ ";
    std::getline(std::cin, input_line);
    std::stringstream ss(input_line);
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
          std::cout << commands[i] << " ";
        }
        std::cout << std::endl;
      } else {
        std::cerr << commands[0] << ": command not found" << std::endl;
      }
    }
  }
}
