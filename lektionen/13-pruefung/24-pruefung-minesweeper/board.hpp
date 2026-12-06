#pragma once

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

#include <vector>
#include <cassert>
#include <utility>

// Represents a Minesweeper board.
// For simplicity, all members are public.
struct Board {
  int row_count; // Number of rows on the board
  int col_count; // Number of cols on the board
  std::vector<std::vector<int>> content; // Board's content
  
  // PRE:  rows and cols >= 1
  // POST: Board has been initialised to all-zeros, with provided dimensions
  Board(int rows, int cols) : row_count(rows), col_count(cols) {
    assert(0 < rows);
    assert(0 < cols);
    
    content = std::vector<std::vector<int>>(rows, std::vector<int>(cols, 0));
  }
  
  // Return the number of rows and cols, respectively, of the board
  
  int rows() const { return row_count; }
  int cols() const { return col_count; }

  // PRE:  row and col must be valid indices into the board
  // POST: Returns the cell at position (row, col)
  const int& at(int row, int col) const {
    assert(0 <= row && row < row_count);
    assert(0 <= col && col < col_count);
    
    return content[row][col];
  }
  
  // Non-const overload
  int& at(int row, int col) {
    return const_cast<int&>(std::as_const(*this).at(row, col));
  }  
  
  // POST: Board's internal representation was output to sink
  void print(std::ostream& sink) const {
    for (auto row : content) {
      for (auto value : row) {
        if (value >= 0) sink << ' ';
        sink << value << ' ';
      }
      
      sink << '\n';
    }
  }
};
