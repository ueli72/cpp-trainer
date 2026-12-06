#pragma once

#include <iostream>
#include <iomanip>

// A Nutrients object represents a set of nutrients (carbs, proteins, fats),
// each expressed in grams.
class Nutrients {
  double carbs;
  double proteins;
  double fats;

public:

  // POST: Constructs the Nutrients object, setting the private members
  Nutrients(double carbs_, double proteins_, double fats_); // TODO

  // PRE: a valid Nutrients object `other`
  // POST: Returns a new Nutrients object, where `carbs`, `proteins`, and `fats`
  //       are each the sum of the corresponding values in `this` and `other`.
  Nutrients operator+(const Nutrients& nutrients) const; // TODO
  
  // PRE: a factor > 0
  // POST: Returns a new Nutrients object, where `carbs`, `proteins`, and `fats`
  //       are each the product of the original value by factor.
  Nutrients operator*(const double factor) const; // TODO
  
  // POST: Returns the total estimated calories of a set of nutrients
  double compute_calories() const {
    return 4.0 * (carbs + proteins) + 9.0 * fats;
  }

  // POST: Prints the Nutrients to the given out-stream.
  void print(std::ostream& out) const {
    // NOTE: You don't need to understand the implementation
    out << std::fixed << std::setprecision(1)
        << "carbs=" << carbs << "g, "
        << "proteins=" << proteins << "g, "
        << "fats=" << fats << "g, "
        << "energy=" << compute_calories() << "kcals";
  }
};


// Output operator for Nutrients
std::ostream& operator<<(std::ostream& out, const Nutrients& nutrients) {
  nutrients.print(out);
  return out;
}
