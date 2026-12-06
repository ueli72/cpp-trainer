#include <string>

// PRE: Given two strings s1 and s2
//
// POST: return true if and only if s1 is a strict prefix of s2, false otherwise
//       strict prefix: there is a string t such that s2 = s1 t and t non-empty
// 
// Examples:
//   * "hello" "hello too" ~~> true
//   * "hello" "hel" ~~> false
//   * "foo" "foo" ~~> false
//   * "" "bar" ~~> true
bool is_prefix(std::string s1, std::string s2){
  return false;
}
