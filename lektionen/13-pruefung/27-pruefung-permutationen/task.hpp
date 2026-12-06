#include <cassert>
#include <iostream>
#include <string>
#include <set>
#include "helpers.hpp"
#include "Alphabet.h"

// Subtask a)
// PRE:  letters is a non-empty string of unique characters.
// POST: Returns the set of permutations of the given letters without repetition.
//       Example "ab" ~~> {"ab", "ba"}.
std::set<std::string> permutations(const std::string& letters) {
  std::set<std::string> result; // std::set is lexicographically ordered
  /*
    Recall:
    - A std::set is ordered
    - Call set.insert(n) to insert a value (no effect if n already contained)
  */
  // TODO
  
  return result;
}


// Subtask b)
// PRE:  letters is a non-empty string of unique characters.
// PRE:  0 < reps
// POST: Returns the set of permutations of the given letters with 
//       exactly reps repetitions.
//       Example "bc", 2 ~~> {"bbcc", "bcbc", "bccb", "cbbc", "cbcb", "ccbb"}.
std::set<std::string> permutations_exact_reps(const std::string& letters, int reps) {
  return {}; // TODO
}

// Subtask c)
// PRE:  letters is a non-empty string of unique characters.
// PRE:  0 < reps
// POST: Returns the set of permutations of the given letters 
//       with up to reps repetitions.
//       Example "a", 3 ~~> {"a", "aa", "aaa"}.
std::set<std::string> permutations_reps(const std::string& letters, int reps) {
  Alphabet alphabet = Alphabet(letters, reps);
  std::set<std::string> result;
  
  // TODO
  // Hint: Call a new function permutations_reps_rec(alphabet, reps, ...) that
  //       implements the actual recursion
  
  return result;
}
