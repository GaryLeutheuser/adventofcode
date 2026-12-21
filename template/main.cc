#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> lines;
  for (std::string line; std::getline(std::cin, line);) {
    lines.push_back(line);
  }

  long long part1 = 0;
  long long part2 = 0;

  std::cout << "part 1: " << part1 << '\n';
  std::cout << "part 2: " << part2 << '\n';
}
