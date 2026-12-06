#include <cassert>
#include <iostream>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <iterator>
#include <cstdlib>
#include "Alphabet.h"
#include "helpers.hpp"
#include "task.hpp"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

void print_random_elements(const std::set<std::string>& perms, int n) {
  if (perms.empty() || n <= 0)
    return;
  
  if (n > static_cast<int>(perms.size()))
    n = static_cast<int>(perms.size());

  for (int i = 0; i < n; ++i) {
    auto offset = std::rand() % perms.size();
    auto it = std::next(perms.begin(), offset);
    
    std::cout << *it << ' ';
  }
}

int main() {
  std::srand(13);
  
  const char marker = '|';
  const char* action = std::getenv("ACTION");
  const bool is_interactive = action != nullptr && std::string(action) == "run";
  const bool sample_if_many = true;

  // Read which function to test
  if (is_interactive) {
    std::cout << "Enter operation to test (perms / exact / reps): ";
  }

  std::string operation;
  std::cin >> operation;

  if (operation != "perms" && operation != "exact" && operation != "reps") {
    std::cout << "\nERROR: unknown operation '" << operation << "'\n";
    return 1;
  }

  if (is_interactive) {
    std::cout << "Enter a string with unique letters from a-z: ";
  }

  std::string letters;
  std::cin >> letters;
  
  auto unique_letters = std::unordered_set<char>(letters.begin(), letters.end());
  if (letters.size() != unique_letters.size()) {
    std::cout << "\nERROR: letters in '" << letters << "' are not unique\n";
    return 1;
  }
  
  int letters_count = static_cast<int>(letters.size());
  
  if (operation == "perms") {
    std::set<std::string> perms = permutations(letters);
    
    if (sample_if_many && letters_count > 4) {
      std::cout << marker << "count = " << std::size(perms) << marker << '\n';
      std::cout << marker << "samples = ";
      print_random_elements(perms, 13);
      std::cout << marker << '\n';
    } else {
      std::cout << marker << ' ' << perms << marker << '\n';
    }
    
    return 0;
  }
  
  // Otherwise, we test for permutations with repetitions
  
  if (is_interactive) {
    std::cout << "Enter reps: ";
  }
  
  int reps;
  std::cin >> reps;
  
  if (reps <= 0) {
    std::cout << "\nERROR: reps must be positive, but was '" << reps << "'\n";
    return 1;
  }  
  
  std::set<std::string> perms;
  
  if (operation == "exact") {
    perms = permutations_exact_reps(letters, reps);
  } else {
    assert(operation == "reps");
    perms = permutations_reps(letters, reps);
  }
  
  if (sample_if_many && ((letters_count >= 2 && reps > 3) || (letters_count >= 3 && reps > 2))) {
    std::cout << marker << "count = " << std::size(perms) << marker << '\n';
    std::cout << marker << "samples = ";
    print_random_elements(perms, 13);
    std::cout << marker << '\n';
  } else {
    // Print all permutations --> tests compare for exact set
    std::cout << marker << ' ' << perms << marker << '\n';
  }

  return 0;
}




// // CURRENTLY NOT USED/NEEDED
// bool is_valid_permutation(
//       const std::string& alphabet, 
//       int reps,
//       const std::string& candidate,
//       bool exact_reps = false) {
  
//   // Check the length first: cheap, but ultimately insufficient
//   int max_length = static_cast<int>(alphabet.size()) * reps;
//   if (static_cast<int>(candidate.size()) > max_length) return false;
//   if (exact_reps && static_cast<int>(candidate.size()) != max_length) return false;

//   // Precompute allowed characters and their maximum count
//   std::unordered_map<char, int> allowed_counts;
//   for (char c : alphabet) {
//     allowed_counts[c] = reps;
//   }

//   // Finally, verify the candidate
//   for (char c : candidate) {
//     if (allowed_counts.find(c) == allowed_counts.end() || allowed_counts[c] == 0) {
//       return false;
//     }
    
//     allowed_counts[c]--; // One c used up
//   }

//   return true;
// }
