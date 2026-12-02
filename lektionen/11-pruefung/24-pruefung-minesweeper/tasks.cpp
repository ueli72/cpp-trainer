#include <vector>
#include <iostream>
#include <cassert>
#include "board.hpp"
#include "tasks.h"

// Prints the board's internal representation. May be helpful for debugging.
std::ostream& operator<<(std::ostream& sink, const Board& board) {
  board.print(sink);
  
  return sink;
}


// PRE:  A valid game board.
// POST: All mines in the board are revealed (i.e., the cells have a value of 9).
void reveal_all_mines(Board& board) {
  // TODO
}

// PRE:  A valid game board, and row and col index of a cell on the board.
// POST: Returns the number of mines surrounding the cell at (row, col)
//       (between 0 and 8, inclusive), or 9 if the cell itself is a mine.
int compute_mine_count(const Board& board, int row, int col) {
  // TODO
}

// PRE:  A valid game board, and a row and col index.
// POST: The board is updated according to the rules of the game.
void play_game_turn(Board& board, int row, int col) {
  // TODO
}

