#include <iostream>
#include <istream>
#include <vector>
#include <sstream>
#include <string>
#include <cassert>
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
  std::cout << "Enter a window size and a window slide:\n";
  std::string line;
  int window_size, window_slide;
  std::cin >> window_size >> window_slide;
  assert(window_size >= 1);
  assert(window_slide >= 1);
  std::cin.ignore(); // to read behind a possible newline char
  std::cout << "Enter a space-separated sequence of numbers and then press enter\n";
  std::getline(std::cin, line);
  std::stringstream ss(line);
  std::vector<int> numbers;
  int num;
  while (ss >> num){
    numbers.push_back(num);
  }
  
  const char marker = '|';

  const int max_sum = max_sliding_window(numbers.begin(), numbers.end(), window_size, window_slide);

  std::cout << "max_sliding_window = "
            << marker
            << max_sum
            << marker
            << '\n';
            
  return 0;
}
