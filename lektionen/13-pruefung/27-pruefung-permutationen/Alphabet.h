#pragma once

#include <string>
#include <map>

class Alphabet {
private:
  std::string letters;        // INV: all letters are unique; immutable after construction
  int size;                   // INV: >= 0
  std::map<char, int> counts; // Maps each letter to how often it is available
  
public:
  // POST: Initialises a new alphabet from the string of (potentially repeating) letters.
  //       The count of each letter matches how often the letter occurred in the string.
  Alphabet(const std::string& letters);
  
  // PRE:  All letters are unique and 0 < reps.
  // POST: Initialises a new alphabet that has each letter reps times.
  Alphabet(const std::string& letters, int reps);

  // --- Functionality ---

  // POST: Returns true iff each letter in the alphabet has zero availability.
  //       I.e. each letter of the alphabet has been used up.
  bool is_empty() const;

  // POST: Returns >= 0 the total sum of letters available in this alphabet
  int get_size() const;
  
  // POST: Returns a string composed of all available letters, in lexicographical order.
  //       Example: if the alphabet contains 'a' two times and 'b' once, the
  //       returned string is "aab".
  std::string get_letters() const;

  // PRE:  c is a letter of this alphabet
  // POST: Returns >= 0 how often c is available in this alphabet.
  int get_count(char c) const;
  
  // POST: Returns true iff there is at least one copy of c available.
  bool is_available(char c) const;

  // PRE:  c appears at least once in the alphabet
  // POST: c's availability is reduced by one.
  //       note that c stays in the alphabet even if count becomes zero
  //       i.e., particularly, iterators will report c
  void take_out(char c);

  // POST: c's availability is incremented by one.
  void give_back(char c);

  // --- Iterator support ---

  std::string::const_iterator begin() const;

  std::string::const_iterator end() const;
  
  // --- Output ---  
  
  void print(std::ostream& sink) const;
};

std::ostream& operator<<(std::ostream& sink, const Alphabet& alphabet);
