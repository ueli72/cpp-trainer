// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "board.hpp"
#include "tasks.h"
#include "test_boards.h"

// using Board = std::vector<std::vector<int>>;

void input_network(std::istream& in, Board& board) {
  for (auto& row : board.content) {
    for (auto& entry : row) {
      in >> entry;
    }
  }
}

Board* get_test_board_by_name(const std::string& id) {
  std::string board_input;
  
  if (id == "b1") board_input = B1;
  else if (id == "b2") board_input = B2;
  else if (id == "b3") board_input = B3;
  else {
    std::cout << "\nERROR: unknown test network '" << id << "'\n"; 
    exit(1);
  }
  
  auto in = std::stringstream(board_input);
  
  int board_rows, board_cols;
  in >> board_rows >> board_cols;
  
  Board* board = new Board(board_rows, board_cols);
  input_network(in, *board);
  
  return board;
}

void print_board(const Board &board) {
  // Calculate total width of the board
  int totalWidth = board.cols() * 4 + 1; // Each cell has width 1 and 3 spaces + 1 border

  // Print top border
  std::cout << std::string(totalWidth, '-') << std::endl;

  // Print the board
  for (int i = 0; i < board.rows(); ++i) {
    std::cout << "|"; // Left border
    for (int j = 0; j < board.cols(); ++j) {
      // Get print character from cell value
      char value;
      if (board.at(i, j) < 0) value = '#';
      else if (board.at(i, j) >= 9) value = 'X';
      else if (board.at(i, j) == 0) value = ' ';
      else value = board.at(i, j) + '0';
      // Print value
      std::cout << " " << value << " ";
      // Print vertical separator
      std::cout << "|";
    }
    std::cout << std::endl;

    // Print horizontal separator after each row except the last one
    if (i < board.rows() - 1) {
        std::cout << "|" << std::string(totalWidth - 2, '-') << "|" << std::endl;
    }
  }

  // Print bottom border
  std::cout << std::string(totalWidth, '-') << std::endl;
}

int main() {
  const std::string marker = "|";
  const char* action = std::getenv("ACTION");
  const bool is_test = action == nullptr || std::string(action) != "test";
  (void)action; // die interaktive Variante (ACTION=run) wird lokal nicht genutzt
  
  Board* board = nullptr;

  if (is_test) {
    std::cout << "Enter game board size (or name): \n";
  }
  
  std::string size_or_name;
  std::getline(std::cin, size_or_name);
  // std::cin >> size_or_name;
  
  if (size_or_name.at(0) == 'b') {
    board = get_test_board_by_name(size_or_name);
  } else {
    if(size_or_name.at(0) < '1' || size_or_name.at(0) > '9') {
      std::cout << "\nERROR: invalid board size '" << size_or_name << "'\n"; 
      exit(1);
    }
    
    // Read board size
    auto in = std::stringstream(size_or_name);
    int board_rows, board_cols;
    in >> board_rows >> board_cols;
    
    // Create a square board of size board_size x board_size
    board = new Board(board_rows, board_cols);
    
    // Read board entries.
    if (is_test) {
      std::cout << "Enter board elements: \n";
    }
    
    input_network(std::cin, *board);
  }
  
  assert(board != nullptr);

  // Read which operation to test
  if (is_test) {
    std::cout << "Enter operation to test (reveal, count, turn): \n";
  }
  
  std::string operation;
  std::cin >> operation;
  
  if (operation != "reveal" && operation != "count" &&  operation != "turn") {
    std::cout << "\nERROR: unknown operation '" << operation << "'\n"; 
    exit(1);
  }
  
  if (operation == "reveal") {
    reveal_all_mines(*board);
    if(is_test) std::cout << "\nResult = \n";
    print_board(*board);
  } else {
    if (is_test) {
      std::cout << "Enter cell position: \n";
    }
    
    int r, c;
    std::cin >> r >> c;
    
    if (operation == "count") {
      int result = compute_mine_count(*board, r, c);
      if(is_test) std::cout << "\nResult = ";
      std::cout << result << '\n';
    } else if (operation == "turn") {
      play_game_turn(*board, r, c);
      if(is_test) std::cout << "\nResult = \n";
      print_board(*board);
    }
  }
  
  return 0;
}
