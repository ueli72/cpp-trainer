#pragma once

#include <iostream>
#include <string>
#include <istream>
#include <cassert>
#include "ebnf_helpers.hpp"
#include "calculator_fixed.hpp"

// PRE:  valid input stream with "/" as next consumable digit
// POST: consumes and returns a double number according to the
//       following EBNF rule
// division_list = '/' expression expression
double division_list(std::istream& input){
  double result = 0; 

  // TODO: IMPLEMENT

  return result;
}

// PRE:  valid input stream with "-" as next consumable digit
// POST: consumes and returns a double number according to the
//       following EBNF rule
// minus_list = '-' expression [expression].
double minus_list(std::istream& input) {
  double result = 0;

  // TODO: IMPLEMENT

  return result;
}

// PRE:  valid input stream with "+" or "*" as next consumable digit
// POST: consumes and returns a double number according to the
//       following EBNF rule
// other_list = ('+' | '*') expression expression { expression }.
double other_list(std::istream& input) {
  double result = 0;

  // TODO: IMPLEMENT

  return result;
}



