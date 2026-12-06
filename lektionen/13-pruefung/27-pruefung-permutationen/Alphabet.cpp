
#include <string>
#include <map>
#include <cassert>
#include <iostream>

#include "Alphabet.h"

// ----------------------------------------------------------------------
// NOTE: See Alphabet.h instead (and ignore the implementation here).
// ----------------------------------------------------------------------


// POST: Initialises a new alphabet from the string of (potentially repeating) letters.
//       The count of each letter matches how often the letter occurred in the string.
Alphabet::Alphabet(const std::string& letters) : letters(""), size(static_cast<int>(letters.size())) {
  for (char c : letters) {
    counts[c] += 1;
    
    if (counts.at(c) == 1) {
      this->letters.push_back(c);
    }
  }
}
  
// PRE:  All letters are unique and 0 < reps.
// POST: Initialises a new alphabet that has each letter reps times.
Alphabet::Alphabet(const std::string& letters, int reps) :
    letters(letters), size(static_cast<int>(letters.size()) * reps) {

  for (char c : letters) {
    counts[c] = reps; 
  }
}

// --- Functionality ---

// POST: Returns true iff each letter in the alphabet has zero availability.
//       I.e. each letter of the alphabet has been used up.
bool Alphabet::is_empty() const {
  return size == 0;
}

// POST: Returns >= 0 the total sum of letters available in this alphabet
int Alphabet::get_size() const {
  return size;
}

// POST: Returns a string composed of all available letters, in lexicographical order.
//       Example: if the alphabet contains 'a' two times and 'b' once, the
//       returned string is "aab".
std::string Alphabet::get_letters() const {
  std::string result;
  result.reserve(size);

  // Iterate over all letters in the map and add them to the result string
  // the number of times they occur in this alphabet
  for (const auto& [letter, count] : counts) {
    result.append(count, letter); // Append letter count times
  }
  
  return result;
}

// PRE:  c is a letter of this alphabet
// POST: Returns >= 0 how often c is available in this alphabet.
int Alphabet::get_count(char c) const {
  return counts.at(c);
}

// POST: Returns true iff there is at least one copy of c available.
bool Alphabet::is_available(char c) const {
  return counts.at(c) > 0;
}


// PRE:  c is available at least once in the alphabet
// POST: c's availability is reduced by one
void Alphabet::take_out(char c) {
  assert(is_available(c));
  
  --counts.at(c);
  --size;
}

// POST: c's availability is incremented by one.
void Alphabet::give_back(char c) {
  ++counts.at(c);
  ++size;
}

// --- Iterator support ---


std::string::const_iterator Alphabet::begin() const {
  return letters.begin();
}

std::string::const_iterator Alphabet::end() const {
  return letters.end();
}

// --- Output ---  

void Alphabet::print(std::ostream& sink) const {
  for (const auto& [letter, count] : counts) {
    sink << '(' << letter << ',' << count << ") ";
  }
}

std::ostream& operator<<(std::ostream& sink, const Alphabet& alphabet) {
  alphabet.print(sink);
  return sink;
}
