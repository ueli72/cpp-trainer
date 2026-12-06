#include <vector>

// PRE:  values is a possibly empty vector of non-negative integers.
// POST: Returns the number of "record" elements in values.
//
// Examples:
//  * []                ~~> 0
//  * [42]              ~~> 1
//  * [3, 1, 4, 4, 5]   ~~> 3   (records: 3, 4, 5)
//  * [5, 4, 3, 2, 1]   ~~> 1   (only 5)
//  * [7, 7, 7, 7]      ~~> 1   (only the first 7)
//  * [1, 2, 2, 3]      ~~> 3   (records: 1, 2, 3)
int count_records(const std::vector<int>& values) {
  return -1; // TODO
}
