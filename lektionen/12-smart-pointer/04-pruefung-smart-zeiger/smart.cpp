#include "smart.h"
#include "tracker.h"

Smart::Smart() /* TODO */ {
  // TODO
}

Smart::Smart(tracked* t) /* TODO */ {
  // TODO
}

Smart::Smart(const Smart& src) /* TODO */ {
  // TODO
}

Smart::~Smart() {
  // TODO
}

Smart& Smart::operator=(const Smart& src) {
  // TODO
  return(*this);
}

tracked& Smart::operator*() {
  return *ptr;
}

const tracked& Smart::operator*() const {
  return *ptr;
}

tracked* Smart::operator->() {
  return ptr;
}

const tracked* Smart::operator->() const {
  return ptr;
}

bool Smart::operator==(const Smart& cmp) const {
  return (ptr == cmp.ptr);
}

bool Smart::operator!=(const Smart& cmp) const {
  return !(*this == cmp);
}

int Smart::get_count() const{
  if (this -> count == nullptr)
    return 0;
  else
    return *(this->count);
}

void your_own_tests() {
  // EXTRA TESTS ?
}

// Answer to optional question
/*
FILL IN WITH YOUR ANSWER
*/
