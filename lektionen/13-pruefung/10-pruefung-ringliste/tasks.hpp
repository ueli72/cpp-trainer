#pragma once

#include <cassert>
#include "CircularLinkedList.hpp"



// PRE: value > 0
// POST: insert a new Node containing the value at the beginning of the list
void CircularLinkedList::insertAtBegin(int value) {
  assert(value > 0);
  // TODO
}

// PRE: value > 0
// POST: insert a new Node containing the value at the end of the list
void CircularLinkedList::insertAtEnd(int value) {
  assert(value > 0);
  // TODO
}

// PRE: value > 0
// POST: removes *all* the nodes with the provided value from the list
//       and deallocates the memory of the deleted nodes.
void CircularLinkedList::removeValues(int value) {
  assert(value > 0);
  // TODO
}

// POST: Deconstructs the whole list, which includes deallocating 
//       all its nodes and the sentinel
CircularLinkedList::~CircularLinkedList() {
  // TODO
}
