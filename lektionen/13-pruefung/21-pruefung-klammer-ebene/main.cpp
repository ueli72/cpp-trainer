#include <iostream>
#include <istream>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------


int main() {
  const char marker = '|';
  std::cout << "Enter a string : \n";
  std::string value;
  std::getline(std::cin, value);
  
  std::cout << marker << "parenthesisation level: " 
            << paren_level(value) 
            << marker << "\n";
  return 0;
}