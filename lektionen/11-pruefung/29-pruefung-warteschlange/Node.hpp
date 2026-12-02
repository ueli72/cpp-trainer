#include <iostream>

// ----------------------------------------------------------------------
// NOTE: Use struct Node in your implementation
// ----------------------------------------------------------------------

struct Node {
  // For simplicity, all member variables are public
  unsigned int weight;
  unsigned int ticket_no;
  Node* next;

  // Node constructor
  Node(unsigned int _weight, unsigned int _number): 
      weight(_weight), ticket_no(_number), next(nullptr) {
        
    // For bookkeeping allocations, please ignore
    ++memory::allocations;
  }


  // ----------------------------------------------------------------------
  // NOTE: You most likely don't need to read or understand any code
  // further down.
  // ----------------------------------------------------------------------
  
  
  bool before(Node& other) const; // To be implemented by you

  // Deconstructor: destructs this node only
  ~Node() {
    // For bookkeeping allocations, please ignore
    --memory::allocations;
  }

  // Prevent copying of nodes
  Node(const Node& n) = delete;
  Node operator=(const Node& n) = delete;
};

std::ostream& operator<<(std::ostream& out, const Node& node) {
  out << "(W=" << node.weight << ",T=" << node.ticket_no << ")";

  return out;
}
