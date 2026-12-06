// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "functions.h"

std::vector<bool> read_booked_seats(bool is_interactive) {
  int n;
  if (is_interactive) std::cout << "Seating map: ";
  std::cin >> n;
  assert(n >= 0);
  std::vector<bool> booked_seats = std::vector<bool>(n);
  for(int i = 0; i < n; ++i){
    int tmp;
    std::cin >> tmp;
    booked_seats.at(i) = tmp;
  }
  return booked_seats;
}

void run(bool is_interactive, const std::string& operation) {
  const std::string marker = "|";
  
  if (operation != "a" && operation != "b" && operation != "c"  && operation != "all") {
    std::cout << "ERROR: unknown operation '" << operation << "'" << '\n'; 
    exit(1);
  }
  
  std::vector<bool> booked_seats = read_booked_seats(is_interactive);
  int start_seat = 0;
  if (operation == "a" || operation == "all") {
    if (is_interactive) std::cout << "Start seat: ";
    std::cin >> start_seat;
  }
  
  int num_seats;
  if (is_interactive) std::cout << "Number of seats: ";
  std::cin >> num_seats;

  if (operation == "a" || operation == "all") {
    if (is_interactive) {
      std::cout << "\nTask 1 - START" << '\n';
    }
    
    bool result = is_valid_allocation(booked_seats, start_seat, num_seats);
    
    std::cout << marker << "is_valid_allocation = " << result << marker;
    if (is_interactive) {
      std::cout << "\nTask 1 - END" << '\n';
    } else {
      bool has_next;
      std::cin >> has_next;
      if (has_next) {
        run(is_interactive, operation);
      }
    }
  } 
  
  if (operation == "b" || operation == "all") {
    if (is_interactive) {
      std::cout << "\nTask 2 - START" << '\n';
    }
    
    int result = number_of_valid_allocations(booked_seats, num_seats);
    
    std::cout << "number_of_valid_allocations = " << marker << result << marker << '\n';
    if (is_interactive) {
      std::cout << "Task 2 - END" << '\n';
    }
  }
  
  if (operation == "c" || operation == "all") {
    if (is_interactive) {
      std::cout << "\nTask 3 - START" << '\n';
    }
    
    int result = max_number_of_groups(booked_seats, num_seats);
    
    std::cout << "max_number_of_groups = " << marker << result << marker << '\n';
    if (is_interactive) {
      std::cout << "Task 3 - END" << '\n';
    }
  }
}

int main() {
  const char* action = std::getenv("ACTION");
  const bool is_interactive = action != nullptr && std::string(action) == "run";

  if (is_interactive) {
    std::cout << "Enter subtask to test (a, b, c or all): ";
  }
  
  std::string operation;
  std::cin >> operation;
  
  run(is_interactive, operation);
  return 0;
}