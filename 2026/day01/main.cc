#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int main() {
  std::vector<std::string> lines;
  for (std::string line; std::getline(std::cin, line);) {
    lines.push_back(line);
  }

  long long part1 = 0;
  long long part2 = 0;

  // Part 1 - we can simply count with an unordered map.
  std::unordered_map<int, int> id_counts = {};
  for (const auto &id_str : lines) {
    if (id_str.empty())
      continue;
    id_counts[std::stoi(id_str)]++;
  }

  std::vector<std::pair<int, int>> sorted_ids(id_counts.begin(),
                                              id_counts.end());

  std::sort(sorted_ids.begin(), sorted_ids.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  part1 = sorted_ids[0].first * sorted_ids[1].first * sorted_ids[2].first;
  part2 = sorted_ids[sorted_ids.size() - 1].first *
          sorted_ids[sorted_ids.size() - 2].first *
          sorted_ids[sorted_ids.size() - 3].first;

  std::cout << "part 1: " << part1 << '\n';
  std::cout << "part 2: " << part2 << '\n';
}
