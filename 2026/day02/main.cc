#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

long long execute_program(std::string program) {
  // Well, we could be overly clever.
  // It's all deterministic:
  // Starting at R, you have R=6, O=1, Y=2, G=3, B=4, V=5
  // Starting at O, you have O=6, Y=1, etc.
  // And you always move to the previous instructions color.
  // We'd have to do a clever trick for the actual math,
  // or we'll have to store it in a lookup table, though.
  // If we had indices for each letter - 0, 1, 2, 3, 4, 5
  // ...could we derive the distances?
  //
  // Say we are at a B. Index 4. We read an R. Index 0.
  // It should be a distance of 3.
  // So we try to find the distance normally: destination - start
  // and we find that we're computing 0 - 4 = -4. Add one and make it positive?
  //
  // Try another... we start at Y and go to B.
  // 5 - 2 = 3. That's right. I guess positive values will always be fine as-is.
  //
  // So let's wrap again. Y to O.
  // 1 - 2 = -1. Our idea of adding 1 doesn't work, it'd be zero. Actually,
  // in the case of a wrap, it's not the space _between_ the numbers you need.
  // It's the distance from the start to the first, and the second to end.
  // It's the inverse. So if we get a negative number (or if end < start), the
  // additional distance is simply (start index) + (6 - end index).
  //
  // Example for G -> Y...
  // The distance is 5 (G->B->V->R->O->Y). Five arrows.
  // The calculated distance per our rule (as G-2 < Y-3) is:
  // 2 + (6 - 3) = 2 + 3 = 5
  //
  // It works great. Let's use it.
  std::unordered_map<char, int> instruction_indices = {
      {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};

  long long distance = 0;
  char current_instruction = 'r';
  for (const char &instruction : program) {
    if (instruction == current_instruction) {
      distance += 6;
      // and the current instruction remains the same.
    } else if (instruction_indices[instruction] <
               instruction_indices[current_instruction]) {
      distance += instruction_indices[instruction] +
                  (6 - instruction_indices[current_instruction]);
      current_instruction = instruction;
    } else {
      distance += instruction_indices[instruction] -
                  instruction_indices[current_instruction];

      current_instruction = instruction;
    }
  }

  return distance;
}

int main() {
  std::vector<std::string> lines;
  for (std::string line; std::getline(std::cin, line);) {
    lines.push_back(line);
  }

  std::string program = lines[0];

  // Part two: re-arrange. We want to put all r's first, obviously, since we
  // start on an r. Then, we should put all v's. Why v? So our first r->v gets
  // at least a 5. Then when we run out of v's, we put the next largest step: b.
  // and so on.
  //
  // since we function-ized our execution, we'll count all the characters of
  // each type in our actual program, then write a new string with those
  // characters in it and execute it. unordered_map is the data structure of
  // the season apparently...
  std::unordered_map<char, int> instruction_counts = {};
  for (const auto &instruction : program) {
    instruction_counts[instruction]++;
  }

  std::string rearranged_program;
  rearranged_program.append(instruction_counts['r'], 'r');
  rearranged_program.append(instruction_counts['v'], 'v');
  rearranged_program.append(instruction_counts['b'], 'b');
  rearranged_program.append(instruction_counts['g'], 'g');
  rearranged_program.append(instruction_counts['y'], 'y');
  rearranged_program.append(instruction_counts['o'], 'o');

  long long part1 = execute_program(program);
  long long part2 = execute_program(rearranged_program);

  std::cout << "part 1: " << part1 << '\n';
  std::cout << "part 2: " << part2 << '\n';
}
