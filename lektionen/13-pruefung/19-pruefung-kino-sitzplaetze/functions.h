#pragma once

#include <cassert>
#include <iostream>
#include <vector>

// PRE:  start_seat >= 0 && num_seats > 0 && booked_seats is a seating map
// POST: Returns true if num_seats consecutive seats starting at index start_seat are available
//       in the booked_seats seating map. Otherwise, it returns false.
//
// Example:
// [0, 0, 0, 1], 0, 3 -> true
// [0, 0, 1], 1 , 2 -> false
bool is_valid_allocation(const std::vector<bool>& booked_seats, int start_seat, int num_seats) {
  return true; // TODO
}

// PRE:  num_seats > 0 && booked_seats is a seating map
// POST: Returns the number of possibilities to allocate num_seats consecutive seats
//       with respect to the booked_seats seating map.
//
// Example:
// [0, 0, 1, 0], 2 -> 1 (starting at 0)
// [0, 1, 0, 0, 0, 0], 2 -> 3 (starting at 2, 3 and 4)
int number_of_valid_allocations(const std::vector<bool>& booked_seats, int num_seats) {
  return -1; // TODO
}

// PRE:  num_seats > 0 && booked_seats is a seating map
// POST: Returns the maximal number of groups of size num_seats that can be
//       placed according to the given seating map.
//
// Example: 
// (starting seats are not unique, but that doesn't affect the max number of groups)
// [0, 0, 0, 1], 2             -> 1 (starting at 0)
// [0, 1, 0, 0, 0, 0, 0], 2    -> 2 (starting at 2 and 4)
// [0, 0, 0, 1, 0, 0, 0, 0], 3 -> 2 (starting at 0 and 4)
int max_number_of_groups(const std::vector<bool>& booked_seats, int num_seats) {
  return -1; // TODO
}
