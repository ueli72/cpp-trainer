#include <iostream>
#include <istream>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------


int main() {
  std::cout << "Enter a sequence of numbers terminating with '0'\n";
  std::vector<unsigned int> values;
  int value;
  do {
    std::cin >> value;
    values.push_back(value);
  } while (value != 0);
  
  std::cout << "find_max = "
            << find_max(values) << std::endl;
  return 0;
}