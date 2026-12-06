#include <iostream>
#include <sstream>
#include "ebnf.h"

// *****************************************************
// NOTE: It should not be necessary for you to read this
// file, and understand its content.
// *****************************************************

// Validates input `is` against the EBNF rule identified by `rule`.
void validate_rule_input(char rule, std::istream& is) {
  bool success = false;
  
  switch (rule) {
    case 'V':
      success = Value(is);
      break;    
    case 'N':
      success = Number(is);
      break;    
    case 'A':
      success = Array(is);
      break;
    case 'I':
      success = Items(is);
      break;
    default:
      std::cout << "ERROR: Input " << rule << " does not identify a rule\n";
      return;
  }
  
  success = success && !lookahead(is); // Input needs to be consumed entirely
  std::cout << (success ? "valid" : "invalid");
}

// Manual testing
void user_run() {
  char rule;
  std::string input;

  std::cout << "Rule to test (N: Number, V: Value, I: Items, A: Array): ";
  std::cin >> rule;
  
  std::cout << "Input string to validate against that rule: ";
  std::cin >> std::ws; // Skip trailing empty lines (if any)
  std::getline(std::cin, input);

  std::stringstream instream(input);
  validate_rule_input(rule, instream);
}

// Autograder-based testing
void autograder_run() {
  const char input_separator = ';';
  const std::string output_separator = ", ";
  const std::string output_delimiter = "";

  std::string rule;
  std::string input;

  // std::cin >> std::ws; // Discard leading whitespace
  
  // First line of input selects rule to test
  std::cin >> std::ws; // Skip trailing empty lines (if any)
  std::getline(std::cin, rule);
  
  // Split next line at separator and create two stringstreams
  std::cin >> std::ws; // Skip trailing empty lines (if any)
  std::getline(std::cin, input, input_separator);
  std::stringstream first(input);
  input = ""; // Clear input (in case separator, or second test input, is missing)
  std::cin >> std::ws; // Skip trailing empty lines (if any)
  std::getline(std::cin, input);
  std::stringstream second(input);

  std::cout << output_delimiter;
  validate_rule_input(rule.at(0), first);
  std::cout << output_separator;
  validate_rule_input(rule.at(0), second);
  std::cout << output_delimiter;
}

int main() {
  const char* action_env = std::getenv("ACTION");
  const std::string action = action_env != nullptr ? action_env : "";
  
  if (action == "test" || action == "submit") 
    autograder_run();
  else 
    user_run();
  
  return 0;
}
