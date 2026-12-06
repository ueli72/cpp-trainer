#pragma once
#include <istream>

// PRE:  valid input stream input
// POST: returns true if further input is available 
//       otherwise false
bool input_available(std::istream& input);

// PRE:  valid input stream input
// POST: the next character at the stream is returned (but not consumed)
//       if no input is available, 0 is returned
char peek(std::istream& input);

// POST: leading whitespace characters are extracted
//       from input, and the first non-whitespace character is returned (but not consumed)
//       if an error or end of stream occurs, 0 is returned
char lookahead(std::istream& input);

// PRE:  Valid input stream input, expected > 0
// POST: If ch matches the next lookahead then it is consumed and true is returned
//       otherwise no character is consumed and false is returned
bool consume(std::istream& input, char expected);
