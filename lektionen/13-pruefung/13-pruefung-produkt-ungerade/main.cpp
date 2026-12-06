#include <iostream>
#include <vector>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

int main(){
  const char marker = '|';
  
  std::cout << "Enter a sequence of non-negative numbers terminating with '-1'\n";
  
  std::vector<int> values;
  int value;
  std::cin >> value;
  while (value != -1) {
    values.push_back(value);
    std::cin >> value;
  }
  
  int result = product_odd_elements(values);
  
  std::cout << "product_odd_elements = "
            << marker  
            << result
            << marker
            << std::endl;
  return 0;
}
