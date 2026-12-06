#include "sorted_list.h"

// post: add a new node with value to the sorted linked list
//       several nodes with the same value are possible
void sorted_list::add(int value){
  // this creates a new node in dynamic memory, wrapped in a shared pointer
  // analogously to new node(value) for normal pointers
  node_ptr newNode = std::make_shared<node>(value); 

  node_ptr prev = nullptr;
  node_ptr n = first;
  while (n != nullptr && n->value < value){
    prev = n;
    n = n->next;
  }
  
  if (prev == nullptr){
    // TODO
  } else {
    // TODO
  }
}

// post: remove the first node which holds 'value', if any.
//       if there is no such node, return false
//       otherwise return true
bool sorted_list::remove(int value){
  // TODO
  return false;
}