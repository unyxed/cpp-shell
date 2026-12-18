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
      if (commands.size() == 1 && commands[0] == "exit") {
        return 0;
      }
      std::cerr << commands[0] << ": command not found" << std::endl;
    }
  }
}
