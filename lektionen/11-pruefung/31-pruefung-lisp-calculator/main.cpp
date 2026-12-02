#include <iostream>
#include <string>
#include <sstream>
#include "calculator.hpp"
  
// *****************************************************
// NOTE: It should not be necessary for you to read this
// file, and understand its content.
// *****************************************************

int main() {
  std::cout << "Enter commands e, m, d, o or l followed by formula to be tested\n";
  std::cout << "> ";
  std::string command;
  std::cin >> command;
  while (command != "end") {
    std::string s;
    std::getline(std::cin, s);
    std::stringstream si(s);
    if (command == "d" || command == "division") {
      std::cout << "|" << division_list(si) << "|";
    } else if (command == "m" || command == "minus") {
      std::cout << "|" << minus_list(si) << "|";
    } else if (command == "o" || command == "other") {
      std::cout << "|" << other_list(si) << "|";
    } else if (command == "e" || command == "expression") {
      std::cout << "|" << expression(si) << "|";
    } else {
      std::cout << "error: did not understand command\n";
    }
    std::cout << "\n> ";
    std::cin >> command;
  }
  std::cout << "good bye.";
  return 0;
}
