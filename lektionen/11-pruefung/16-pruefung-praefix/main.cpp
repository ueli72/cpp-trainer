#include <iostream>
#include <istream>
#include <string>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

int main(){
  const char* action = std::getenv("ACTION");
  const char marker = '|';
  
  std::cout << "Enter two strings, each terminating with the end of the line.\n";
  std::string s1;
  std::getline(std::cin, s1);
  std::string s2;
  std::getline(std::cin, s2);

  std::cout << "is_prefix = "
            << marker
            << is_prefix(s1,s2)
            << marker;
            
            
  if (action != nullptr && std::string(action) == "test"){
    std::string s3;
    std::getline(std::cin, s3);
    std::string s4;
    std::getline(std::cin, s4);
    
    std::cout << " "
            << marker
            << is_prefix(s3,s4)
            << marker;
  }
  return 0;
}
