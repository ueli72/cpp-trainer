#include <iostream>
#include <istream>
#include <vector>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

void print_vec(const std::vector<int>& vec){
  int size = vec.size();
  for (int i = 0; i < size; i++) {
    if (i > 0) {
      std::cout << " ";  
    }
    std::cout << vec[i];
  }
}

int main() {
  std::cout << "Enter a sequence of numbers (>=0) terminating with '-1'\n";
  std::vector<int> numbers = {};
  int number;
  do {
    std::cin >> number;
    if (number != -1)
      numbers.push_back(number);
  } while (number != -1);
  
  const char marker = '|';
  
  reverse(numbers);

  std::cout << "reverse = " << marker;
  print_vec(numbers);
  std::cout << marker << '\n';
            
  return 0;
}





