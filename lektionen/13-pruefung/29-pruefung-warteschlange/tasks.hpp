#include <cassert>
#include "PriorityQueue.hpp"

// POST: Returns true if this node goes before the other node, according to
//       the customer queueing order described in the exercise.
bool Node::before(Node& other) const {
  todo(); // TODO: Replace with your code
}

// POST: Deconstructs the whole queue, which includes deallocating 
//       all its nodes
PriorityQueue::~PriorityQueue() {
  todo(); // TODO: Replace with your code
}

// PRE:  Queue is not empty
// POST: Returns the number of the ticket that is first in the queue, 
//       removes the corresponding node, and frees the node's memory
unsigned int PriorityQueue::pop() {
  todo(); // TODO: Replace with your code
}

// PRE:  _weight != 0
// PRE:  _ticket_no != 0, and each ticket numbers is unique
// POST: Inserts a new node, with the given weight and ticket number,
//       at its right place in the queue, i.e. according to the ordering policy
void PriorityQueue::insert(unsigned int _weight, unsigned int _ticket_no) {
  Node* node = new Node(_weight, _ticket_no);
  todo();
}