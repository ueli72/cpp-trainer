// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "task.h"

void display(std::vector<int>& vec, std::string sep, char ends = '\n') {
  if (vec.size() == 0) {
    std::cout << ends;
    return;
  }
  std::cout << vec[0];
  for (unsigned int i = 1; i < vec.size(); ++i) {
    std::cout << sep << vec[i];
  }
  std::cout << ends;
}


int main() {
  const std::string marker = "|";
  const char* action = std::getenv("ACTION");
  const bool interactive = action != nullptr && std::string(action) == "run";

  // Read which operation to test
  if (interactive) {
    std::cout << "Enter \"S\" (for sea view) or \"B\" (for beach view), ";
    std::cout << "followed by heights, ending with a non-digit char:\n";
    std::cout << "Please note that negative integers will be treated as 0 (no building).\n";
    std::cout << "Example: S 4 3 2 1 #\n";
  }
  
  int v;
  char choice;
  std::vector<int> heights;
  std::vector<int> result;

  std::cin >> choice;
  while (std::cin >> v) {
    if (v <= 0) {
      heights.push_back(0);
    } else {
      heights.push_back(v);
    }
  }

  if (choice == 'S') {
    if (interactive) {
      std::cout << "Running sea view with heights [";
      display(heights,  ", ", '\0');
      std::cout << "] ...\n";
    }
    result = buildings_sea_view(heights);
  } else if (choice == 'B') {
    if (interactive) {
      std::cout << "Running beach view with heights [";
      display(heights,  ", ", '\0');
      std::cout << "] ...\n";
    }
    result = buildings_beach_view(heights);
  } else {
    std::cout << "Invalid input. Please try again.\n";
  }
  
  if (interactive) {
    std::cout << "Result: [";
    display(result,  ", ", '\0');
    std::cout << "]\n";
  } else {
    display(result,  " ");
  }
  
  return 0;
}
