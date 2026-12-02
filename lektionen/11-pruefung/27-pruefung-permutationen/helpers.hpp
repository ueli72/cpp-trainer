#pragma once

#include <iostream>
#include <string>
#include <set>

// POST: Outputs all elements of set to sink.
std::ostream& operator<<(std::ostream& sink, const std::set<std::string>& set) {
  for (auto elem : set) {
    sink << elem << " ";
  }
  
  return sink;
}

// PRE:  str is non-empty and idx a valid index into str.
// POST: Returns a copy of str with the character at idx removed.
//
// NOTE: Probably not needed if you work with class Alphabet.
std::string remove_at(const std::string& str, int idx) {
  assert(!str.empty());
  assert(0 <= idx);
  assert(idx < static_cast<int>(str.size()));
  
  return str.substr(0, idx) + str.substr(idx + 1);
}
