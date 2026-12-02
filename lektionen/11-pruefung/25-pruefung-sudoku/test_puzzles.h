// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

// NOTE: Multi-line macros require continuation characters '\' to be the last 
//       character on a line. Thus, remove any trailing whitespace.

// good for all 3
#define B1 "\
  4\n\
  1 0 4 2\n\
  0 2 1 0\n\
  2 4 3 0\n\
  0 3 0 4\n"

// violates all 3
#define B2 "\
  4\n\
  1 0 4 1\n\
  0 2 1 3\n\
  2 0 3 0\n\
  0 3 0 4\n"

// good for all 3
#define B3 "\
  9\n\
  5 3 0 0 7 0 0 0 1\n\
  6 0 0 1 9 5 0 0 0\n\
  0 9 8 0 0 0 3 6 0\n\
  8 0 0 0 6 0 0 0 3\n\
  4 0 0 8 5 3 0 0 1\n\
  7 0 0 0 2 0 0 0 6\n\
  0 6 7 0 0 0 2 8 0\n\
  0 0 0 4 1 9 0 0 5\n\
  0 0 0 0 8 0 0 7 9\n"

// violates all 3
#define B4 "\
  9\n\
  5 3 0 0 7 0 0 0 1\n\
  6 0 0 1 9 5 0 0 0\n\
  0 9 8 0 0 0 3 6 0\n\
  8 0 0 0 6 0 0 0 3\n\
  4 0 0 8 5 3 0 0 1\n\
  7 0 0 0 2 0 0 0 6\n\
  0 6 7 0 0 0 2 8 0\n\
  0 0 0 4 1 9 0 0 5\n\
  7 0 0 0 8 0 0 7 9\n"
