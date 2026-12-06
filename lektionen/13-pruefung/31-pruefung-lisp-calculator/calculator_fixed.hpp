double expression(std::istream& input);
double list(std::istream& input);
double number(std::istream& input);
double minus_list(std::istream& input);
double other_list(std::istream& input);
double division_list(std::istream& input);

// call this in order to end the program in case there is an error
// error handling is not required in this exercise, though
void error() {
  std::cout << "error|" << std::endl;
  exit(0);
}

// digit = '0' | '1' | ... | '9'.
bool is_digit(char ch) {
  return ch >= '0' && ch <= '9';
}

// PRE:  valid input stream with a digit as next consumable character
// POST: returns a double consumed from the stream
// number = digit {digit} [ '.' digit {digit} ]
double number(std::istream& input) {
  char ch = lookahead(input);
  if (!is_digit(ch)) error();
  input >> ch;
  double num = ch - '0';
  ch = peek(input);
  while(is_digit(ch) && input >> ch) { // read remaining digits
    num = num * 10 + ch - '0';
    ch = peek(input);
  }
  if (peek(input) == '.') {
    consume(input, '.');
    ch = peek(input);
    assert(is_digit(ch));
    input >> ch;
    double basis = 0.1;
    do {
      num += basis * (ch - '0');
      basis *= 0.1;
      ch = peek(input);
    } while(is_digit(ch) && input >> ch);
  }
  return num;
}

// PRE:  valid input stream with "(" or a digit as next consumable character
// POST: extracted expression from input, and
//       return its value
// expression =  list | number
double expression(std::istream& input) {
  double result = -1;
  char ch = lookahead(input);
  if (ch == '(' ) {
    result = list(input);
  } else if (is_digit(ch)) {
    result = number(input);
  } else {
    error();
  }
  return result;
}

// PRE:  valid input stream with "(" as next consumable digit
// POST: consumes and returns a double number according to the
//       following EBNF rule
// list = '(' minus_list | division_list | other_list ')'.
double list(std::istream& input) {
  double result = 0;
  
  if (!consume(input, '(')) error();
  char op = lookahead(input);
  if (op == '+' || op == '*') {
    result = other_list(input);
  } else if (op == '/') {
    result = division_list(input);
  } else if (op == '-') {
    result = minus_list(input);
  } else { 
    error();
  }
  if(!consume(input, ')')) error();
  
  return result;
}


