#include <istream>
#include "ebnf_helpers.h"

// File ebnf_helpers.h contains basic EBNF functionality, including:
//   * lookahead
//   * consume
//   * isDigit
//
// That file also contains the implementations of the following rules:
//   * Digit = '0' | '1' | '2' | '3' | '4' | '5' | '6' | '7' | '8' | '9'  
//   * Null = 'n'

// Forward declarations (just ignore)
bool Number(std::istream& is);
bool Value(std::istream& is);
bool Items(std::istream& is);
bool Array(std::istream& is);

// Number = Digit { Digit }
bool Number(std::istream& is) {
  // hint:
  // function Digit in ebnf_helpers.h consumes leading whitespaces
  // take into account that a number must not contain whitespaces
  // (the EBNF does not specify this)
  return false; // TODO
}

// Value = Null | Number | Array
bool Value(std::istream& is) {
  return false; // TODO
}

// Items = Value | Value ',' Items
bool Items(std::istream& is) {
  return false; // TODO
}

//Array = '[' ']' | '[' Items ']'
bool Array(std::istream& is) {
  if (consume(is, '[')) {
    return false; // TODO
  }
  
  return false;
}
