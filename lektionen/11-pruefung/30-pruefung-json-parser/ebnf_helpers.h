#include <istream>
#include <cassert>

// PRE:  Valid input stream input.
// POST: Returns true if further input is available, otherwise false.
bool input_available(std::istream& input){
  input.peek(); // in case end of input has not yet been seen
  return input.good();
}

// PRE:  Valid input stream input.
// POST: The next character at the stream is returned (but not consumed).
//       Leading whitespace is not skipped.
//       If an error or end of stream occurs, 0 is returned.
char peek(std::istream& input) {
  if (input_available(input)){
    return input.peek();
  } else {
    return 0;
  }
}

// PRE:  Valid input stream input.
// POST: The next character at the stream is returned (but not consumed).
//       Leading whitespace is skipped.
//       If an error or end of stream occurs, 0 is returned.
char lookahead(std::istream& input) {
  input >> std::ws;         // skip whitespaces
  return peek(input);
}

// PRE:  Valid input stream input, and expected > 0.
// POST: If ch matches the next lookahead then it is consumed and true is 
//       returned. Otherwise, no character is consumed and false is returned.
bool consume(std::istream& input, char expected) {
  assert(expected > 0);
  if (lookahead(input) == expected) {
    input.get();
    assert(input.good());
    return true;
  }
  return false;
}

// POST: Returns true if ch is an Arabic numeral (i.e. '1' to '9').
bool isDigit(char ch) {
  return '0' <= ch && ch <= '9';
}

// Null = 'n'.
bool Null(std::istream& is) {
  return consume(is, 'n');
}

// Digit = '0'|'1'|'2'|'3'|'4'|'5'|'6'|'7'|'8'|'9'.
bool Digit(std::istream& is) {
  char ch = lookahead(is);
  
  return isDigit(ch) && consume(is, ch);
}
