// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

#include <iostream>
#include <sstream>
#include <vector>
#include <cmath>
#include "tasks.h"
#include "test_puzzles.h"

using Board = std::vector<std::vector<int>>;

bool is_valid_puzzle(const int n, const Board& board) {
  return check_all_rows(n, board) &&
    check_antidiag(n, board) &&
    check_all_subboxes(n, board);
}

void input_board(std::istream& in, Board& board) {
  for (auto& row : board) {
    for (auto& entry : row) {
      in >> entry;
    }
  }
}

void get_test_board_by_name(const std::string& id, int &n_squared, Board &b) {
  std::string board_input;
  
  if (id == "b1") board_input = B1;
  else if (id == "b2") board_input = B2;
  else if (id == "b3") board_input = B3;
  else if (id == "b4") board_input = B4;
//  else if (id == "b5") board_input = B5;
  else {
    std::cout << "\nERROR: unknown test puzzle '" << id << "'\n"; 
    exit(1);
  }
  
  auto in = std::stringstream(board_input);
  in >> n_squared;
  
  b = Board(n_squared, std::vector<int>(n_squared));
  input_board(in, b);
}

int main() {
  const char* action = std::getenv("ACTION");
  const bool is_test = action != nullptr && std::string(action) == "run";

  int case_num;
  if (is_test) {
    std::cout << "Enter number of test cases: \n";
  }
  std::cin >> case_num;

  while (case_num--) {
    int n_squared, n;
    Board board;
  
    // Read which operation to test
    if (is_test) {
      std::cout << "Enter puzzle board size (or name): \n";
    }
    
    std::string size_or_name;
    std::cin >> size_or_name;
    
    if (size_or_name.at(0) == 'b') {
      get_test_board_by_name(size_or_name, n_squared, board);
    } else {
      if(size_or_name.at(0) < '1' || size_or_name.at(0) > '9') {
        std::cout << "\nERROR: invalid board size '" << size_or_name << "'\n"; 
        exit(1);
      }
      
      // Read board size
      auto in = std::stringstream(size_or_name);
      in >> n_squared;
      
      // Create a square board of size n^2 * n^2
      board = Board(n_squared, std::vector<int>(n_squared));
      
      // Read board entries.
      if (is_test) {
        std::cout << "Enter board elements: \n";
      }
      
      input_board(std::cin, board);
    }
    
    n = sqrt(n_squared);
    
    if (is_test) {
      std::cout << "Enter which rule to test: \n";
    }
    
    std::string rule;
    std::cin >> rule;
    
    std::string marker1 = "|";
    std::string marker2 = "|";
    
    bool result;
    if (rule == "all") {
      result = is_valid_puzzle(n, board);
    }
    else if (rule == "row") {
      result = check_all_rows(n, board);
    }
    else if (rule == "box") {
      result = check_all_subboxes(n, board);
    }
    else if (rule == "antidiag") {
      result = check_antidiag(n, board);
    } else {
      std::cout << "Invalid rule '" << rule << "'\n";
      return 0;
    }
    std::cout << marker1 << (result ? "Yes" : "No") << marker2 << "\n";
  }
  
  return 0;
}
