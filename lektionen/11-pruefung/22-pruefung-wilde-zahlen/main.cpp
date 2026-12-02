#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <vector>
#include <tuple>
#include "functions.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file.
// ----------------------------------------------------------------------

std::tuple<std::vector<int>, int> read_number_system_parameters(bool is_interactive) {
  // Read the weird number system: the bases ...
  if (is_interactive) {
    std::cout << "Enter the number of bases: ";
  }
  int n;
  std::cin >> n;

  if (is_interactive) {
    std::cout << "Enter the " << n << " bases: ";
  }
  std::vector<int> bases(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> bases.at(i);
  }

  // ... and the maximum value.
  if (is_interactive) {
    std::cout << "Enter max_val: ";
  }
  int max_val;
  std::cin >> max_val;
  
  return {bases, max_val};
}

std::set<int> read_valid_numbers(bool is_interactive) {
  if (is_interactive) {
    std::cout << "Enter the number of weird numbers: ";
  }
  int n;
  std::cin >> n;

  if (is_interactive) {
    std::cout << "Enter the " << n << " numbers (last number becomes max_val): ";
  }
  std::set<int> valid_numbers;
  for (int i = 0; i < n; ++i) {
    int number;    
    std::cin >> number;
    valid_numbers.insert(number);
  }
  
  return valid_numbers;
}

int main() {
  const char marker = '|';
  const char* action = std::getenv("ACTION");
  const bool is_interactive = action != nullptr && std::string(action) == "run";

  // Read which operation to test.
  if (is_interactive) {
    std::cout << "Enter operation to test (round / add / valid): ";
  }
  std::string operation;
  std::cin >> operation;

  if (operation != "valid" && operation != "round" && operation != "add") {
    std::cout << "\nERROR: unknown operation '" << operation << "'\n";
    return 1;
  }
  
  if (operation == "valid") {
    const auto [bases, max_val] = read_number_system_parameters(is_interactive);
    
    std::set<int> valid_numbers = compute_valid_numbers(bases, max_val);
  
    std::cout << "result = " << marker;
    bool first = true;
    for (int v : valid_numbers) {
      if (!first) std::cout << ' ';
      std::cout << v;
      first = false;
    }
    std::cout << marker << '\n';    
  } else {
    auto valid_numbers = read_valid_numbers(is_interactive);
    int max_val = *valid_numbers.rbegin(); // Get the set's last (= largest) element
    
    if (operation == "round") {
      if (is_interactive) {
        std::cout << "Enter the value to round up: ";
      }
      int value;
      std::cin >> value;
  
      int result = round_up(value, valid_numbers);
      std::cout << "result = " << marker << result << marker << '\n';
    } else { // operation == "add"
      if (is_interactive) {
        std::cout << "Enter the two numbers to add (a b): ";
      }
      int a, b;
      std::cin >> a >> b;
  
      int result = add(a, b, max_val, valid_numbers);
      std::cout << "result = " << marker << result << marker << '\n';
    }
  }

  return 0;
}
