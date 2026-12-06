

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------


// Namespace and allocation integer are used for testing
namespace memory {
  int allocations = 0;
}

#include <cassert>
#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <ctime>
#include "tasks.hpp"

inline const std::string to_string(bool b) {
  return b ? "true" : "false";
}

void on_terminate() noexcept {
  if (auto current_exception = std::current_exception()) { 
    try {
      // Rethrow to recognize exception type  
      rethrow_exception(current_exception);
    } catch (const MissingImplementationException&) {
      // Silently discard these exceptions
    }
  }
}

unsigned int random_weight() {
  return std::rand() % 17 + 1;
}

void interactWithUser() {
  PriorityQueue queue;
  std::string op;
  
  // Input and execute queue commands, until the user exits the program
  while (true) {
    std::cin >> op;
    if (op == "before") {
      unsigned int weight1, ticket_no1, weight2, ticket_no2;
      std::cin >> weight1 >> ticket_no1 >> weight2 >> ticket_no2;
      Node node1(weight1, ticket_no1);
      Node node2(weight2, ticket_no2);
      std::cout << to_string(node1.before(node2)) << '\n';
      // This exit allows gaining points for before without
      // implementing the destructor.
      exit(0);
    } else if (op == "create") {
      unsigned int length;
      std::cin >> length;
      assert(length >= 1);
      std::srand(length);
      unsigned int ticket_no = length;
      Node* head = new Node(random_weight(), ticket_no);
      Node* pred = head;
      for (unsigned int i = 1; i < length; ++i) {
        ticket_no++;
        pred->next = new Node(random_weight(), ticket_no);
        pred = pred->next;
      }
      queue.replace(head);
    } else if (op == "insert" || op == "i") {
      // insert, read weight
      unsigned int weight, ticket_no;
      std::cin >> weight >> ticket_no;
      queue.insert(weight, ticket_no);
    } else if (op == "pop" || op == "p") {
      // pop first node and output its ticket_no
      if (queue.empty()) {
        std::cout << "Empty";
      } else {
        std::cout << "Popped=" << queue.pop() << '\n';
      }
    } else if (op == "show" || op == "s") {
      // output the queue
      std::cout << queue << '\n';
    } else if (op == "exit" || op == "e") {
      // exit
      return;
    } else {
      std::cout << "Unknown command: " << op << '\n';
    }
  }
}


int main () {
  std::set_terminate(&on_terminate);
  
  std::cout << "enter commands, any of \n";
  std::cout << "create <L> | pop | insert <W> <T> ";
  std::cout << "| show | exit ";
  std::cout << "| before <W1> <T1> <W2> <T2>\n";
  interactWithUser();
  
  if (memory::allocations != 0) {
    std::cout << "Memory leak: Your program does not deallocate all "
                 "allocated memory" << '\n';
    return 1;
  } else {
    return 0;
  }
}
