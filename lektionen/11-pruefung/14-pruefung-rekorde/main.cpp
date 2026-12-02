#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

int main() {
  const char marker = '|';
  const char* action = std::getenv("ACTION");
  const bool is_interactive = action != nullptr && std::string(action) == "run";

  // Read the vector (a sequence of non-negative integers terminated by -1)
  if (is_interactive) {
    std::cout << "Enter a sequence of non-negative numbers terminated with '-1': ";
  }

  std::vector<int> values;
  int x;

  while (std::cin >> x && x >= 0) {
    values.push_back(x);
  }

  int result = count_records(values);
  std::cout << "result = " << marker << result << marker << '\n';

  return 0;
}