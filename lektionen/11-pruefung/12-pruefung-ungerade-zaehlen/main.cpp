#include <iostream>
#include <vector>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

int main(){
  const char marker = '|';
  
  std::cout << "Enter a sequence of numbers terminating with '-1'\n";
  
  std::vector<unsigned int> values;
  int value;
  std::cin >> value;
  while (value != -1) {
    values.push_back(value);
    std::cin >> value;
  }
  
  unsigned int result = count_odd_elements(values);
  
  std::cout << "count_odd_numbers = "
            << marker  
            << result
            << marker
            << std::endl;
  return 0;
}
