#include <iostream>
#include <vector>
#include <string>
#include "node.hpp"
#include "tasks.hpp"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------


void print_names(const std::vector<std::string>& names) {
  bool printed = false;
  
  for (const std::string& name : names) {
    if (printed)
      std::cout << " ";
    std::cout << name;
    printed = true;
  }
  std::cout << "#";
  std::cout << std::endl;
}

int main() {
  const char* action = std::getenv("ACTION");
  const bool is_test = action != nullptr && std::string(action) == "run";

  int t, n;
  
  if (is_test) {
    std::cout << "Enter number of people in the initial circle: \n";
  }
  std::cin >> t;

  if (is_test) {
    std::cout << "Enter names of people in the initial circle: \n";
  }
  
  std::string name;
  t--;
  std::cin >> name;
  Node* head = new Node();
  head->name = name;
  
  Node* curr = head;
  while (t--) {
    std::cin >> name;
    Node* added = new Node();
    curr->next = added;
    added->name = name;
    curr = added;
  }
  curr->next = head;
  
  if (is_test) {
    std::cout << "Enter number of operations: \n";
  }
  std::cin >> n;
  
  while (n--) {
    std::string op;
    std::cin >> op;
    
    if (op == "Print") {
      std::vector<std::string> names = get_names(head);
      std::cout << "#";
      print_names(names);
//      std::cout << "#" // done inside print_names function
    } else if (op == "Find") {
      Node* last = find_last(head);
      std::cout << "#";
      std::cout << last->name << "#" << std::endl;
    } else if (op == "Add") {
      int p;
      std::cin >> name >> p;
      head = add_name(head, name, p);
    } else if (op == "Play") {
      int m, r;
      std::cin >> m >> r;
      head = play_game(head, m, r);
    } else {
      std::cout << "Invalid operation.\n";
    }
  }

  return 0;
}
