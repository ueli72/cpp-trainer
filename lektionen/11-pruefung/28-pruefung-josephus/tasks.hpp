#pragma once

#include <string>
#include <iostream>
#include <cassert>
#include "node.hpp"

// PRE:  'head' != nullptr is the head of a non-empty cyclic linked list
// POST: Returns a list containing each person's name in the order starting from 'head'
std::vector<std::string> get_names(Node* head) {
  std::vector<std::string> names;
  // TODO
  return names;
}

// PRE:  'head' != nullptr is the head of a non-empty cyclic linked list
// POST:  Returns the node preceding (i.e. pointing to) 'head'
Node* find_last(Node* head) {
  return nullptr; // TODO
}

// PRE:  'head' != nullptr is the head of a non-empty cyclic linked list
// PRE   Insert position 'p' >= 0, where 'p' == 0 denotes 'head'
// POST: Inserts 'name' at position 'p' in the circle and returns the new head
Node* add_name(Node* head, const std::string name, int p) {
  return nullptr; // TODO
}

// PRE:  'head' != nullptr is the head of a non-empty cyclic linked list
// PRE   'm' > 0 and 'r' >= 0
// POST: Removes every m-th person, until either 'r' people have been removed
//       or only one person is left in the circle.
// POST: Returns the new head.
Node* play_game(Node* head, int m, int r) {
  return nullptr; // TODO
}
