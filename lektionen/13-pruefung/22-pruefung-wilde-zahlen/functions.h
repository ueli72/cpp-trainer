#include <set>
#include <vector>

// Subtask a)
// PRE:  valid_numbers is non-empty (e.g. the result of compute_valid_numbers);
//       value is in the range [1, largest element of valid_numbers].
// POST: Returns the smallest valid number that is >= value.
int round_up(int value, const std::set<int>& valid_numbers) {
  return -1; // TODO
}

// Subtask b)
// PRE:  a and b are valid weird numbers; max_val >= 1.
// PRE:  integer addition a + b does not overflow
// PRE:  valid_numbers is the set of valid numbers of the system.
// POST: Returns the result of the *weird addition* of a and b.
int add(int a, int b, int max_val, const std::set<int>& valid_numbers) {
  return -1; // TODO
}

// Subtask c)
// PRE:  bases contains integers > 0; max_val >= 1.
// POST: Returns all valid numbers of the given weird number system,
//       i.e. the value 1 and every power b, b^2, b^3, ... of each base b > 1
//       that does not exceed max_val.
std::set<int> compute_valid_numbers(const std::vector<int>& bases, int max_val) {
  std::set<int> valid_numbers;
  /*
    Recall:
    - A std::set is ordered
    - Call set.insert(n) to insert a value (no effect if n already contained)
  */
  
  // TODO
  
  return valid_numbers;
}
