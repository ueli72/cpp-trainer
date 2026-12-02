#include <vector>
#include <climits>
using iterator = std::vector<int>::const_iterator;

// PRE:  [begin, end) is a valid iterator range within a vector (possibly empty).
//       window_size >= 1, window_slide >= 1.
//       The sum of any window fits within a C++ int.
//       The iterator supports the "<" relation, as well as "+" (to move multiple steps)
// POST: Returns the maximum sum over all sliding windows starting at positions 
//       `begin` + k*`window_slide`, for k >= 0, within [begin, end).
//       Each window includes up to window_size consecutive elements from its start.
//       The final windows may contain fewer than window_size elements if it ends past `end`.
//       Returns INT_MIN if the range is empty.
//
// Example [1, 2, 3, 4]:
//  * window_size=3, slide=1 
//    ~~> [|1, 2, 3|, 4,]   [1, |2, 3, 4|],  [1, 2, |3, 4|],  [1, 2, 3, |4|] ~~> 9
//                              ^^^^^^^^^
//  * window_size=3, slide=2 
//    ~~> [|1, 2, 3|, 4,]   [1, 2, |3, 4|] ~~> 7
//                                  ^^^^^
//  * window_size=2, slide=2 
//    ~~> [|1, 2|, 3, 4,]   [1, 2, |3, 4|] ~~> 7
//                                  ^^^^^
int max_sliding_window(iterator begin, iterator end, int window_size, int window_slide) {
  return -1;
}
