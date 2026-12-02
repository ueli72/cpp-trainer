

// ----------------------------------------------------------------------
// NOTE: You most likely only need to know that PriorityQueue has a
//       member variable head of type Node*.
// ----------------------------------------------------------------------


// The PriorityQueue class contains a linked list that starts at member 
// variable head, and it provides suitable functionality (e.g. insert a new 
// element), and basic memory management.

#include <cassert>
#include <iostream>
#include <stdexcept>
#include "Node.hpp"

class PriorityQueue {
private:
  Node* head;

public:
  // constructor: initialize an empty queue
  PriorityQueue(): head(nullptr) {}

  // TODO: implement
  ~PriorityQueue();

  // TODO: implement
  void insert(unsigned int _weight, unsigned int _ticket_no);

  // TODO: implement
  unsigned int pop();


  bool empty() {
    return head == nullptr;
  }
  
  
  // ----------------------------------------------------------------------
  // NOTE: You most likely don't need to read or understand any code
  // further down.
  // ----------------------------------------------------------------------  


  void show(std::ostream& out) const {
    out << "Queue=[";
    
    if (head != nullptr) {
      out << *head;
      
      for (Node* curr = head->next; curr != nullptr; curr = curr->next) {
        out << ',' << *curr;
      }
    }
    
    out << "]";
  }

  Node* replace(Node* new_head) {
    Node* old_head = head;
    head = new_head;
    
    return old_head;
  }
  
  // Prevent copying a PriorityQueue
  PriorityQueue(const PriorityQueue&) = delete;
  PriorityQueue operator=(const PriorityQueue&) = delete;  
};

std::ostream& operator<<(std::ostream& out, const PriorityQueue& queue) {
  queue.show(out);
  return out;  
}

struct MissingImplementationException: public std::exception {
  const char* what() const noexcept {
    return "An implementation is missing";
  }
};

inline void todo() {
  throw MissingImplementationException();
}
