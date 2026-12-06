#include <iostream>
#include <cassert>
#include <vector>
#include <iomanip>

// PRE:   a string s
//
// POST: return the maximum parenthesization level of s, i.e. the maximum number of
//       simultaneously open opening parentheses that have matching closing parentheses.
//       If there is any opening or closing parenthesis in the string
//       that does not have a matching closing or opening parenthesis, respectively,
//       then -1 is returned
// Examples
//  (())() --> 2
//  (x)y) --> -1
//  abc --> 0
//  (Hello --> -1
//  ( Hello ))( --> -1 

int paren_level(const std::string& s) {
  const int Invalid = -1;
  return -2;
}
