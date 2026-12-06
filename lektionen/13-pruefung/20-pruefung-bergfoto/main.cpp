#include <iostream>
#include <vector>
#include <sstream>
#include "area.hpp"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file.
// However, it might help answer your questions
// about how input/output is performed.
// ----------------------------------------------------------------------

int main() {
  const char* action = std::getenv("ACTION");
  const bool is_test = action == nullptr || std::string(action) != "test";
  const char marker = '|';
  
  if (is_test) {
    std::cout << "Enter a sequence of space separated integers to represent the mountain (terminated by end of line):" << std::endl;
  }
  
  std::vector<unsigned int> mountain;
  unsigned int height;
  
  std::string line;
  std::getline(std::cin, line);
  std::istringstream iss(line);
  
  while (iss >> height) {    
    mountain.push_back(height);
  }
  
  if (is_test) {
    std::cout << "Select the function to test: (L/R/A/M)" << std::endl;
  }
  
  std::string func;
  std::cin >> func;
  
  if (func == "M"){
    std::cout << "Maximum area: "<< marker << max_mountain_area(mountain) << marker << std::endl;
  } else {
    if (is_test) {
      std::cout << "Select the index:" << std::endl;
    }
    unsigned int position;
    std::cin >> position;
    
    if (func == "L"){
      std::cout << "left: " << marker << look_left(position, mountain) << marker << std::endl;
    } else if (func == "R"){
      std::cout << "right: " << marker << look_right(position, mountain) << marker << std::endl;
    } else if (func == "A"){
      std::cout << "Area at position: " << marker << mountain_area(position, mountain) << marker << std::endl;
    }
    
  }
  
  
  return 0;
}
