#pragma once
#include <iostream>
#include <iomanip>
#include "Nutrients.hpp"

// An Ingredient object represents an ingredient with a name, a quantity in grams
// and the corresponding nutritional values for that quantity.
// INV: quantity > 0
class Ingredient {
  std::string name; // a generic name, e.g., "butter"
  double quantity;  // a quantity in grams, always > 0
  Nutrients nutrients {0, 0, 0};  // nutrients breakdown for the given quantity
  
public:

  // PRE: ingredient_quantity > 0
  Ingredient(std::string ingredient_name, double ingredient_quantity, Nutrients ref_nutrients) {
    name = ingredient_name;
    quantity = ingredient_quantity;
    nutrients = ref_nutrients;
  }
  
  // PRE: a `new_quantity` value, strictly greater than 0.
  // POST: update the `quantity` and `nutrients` values of the Ingredient
  //       to reflect the new quantity.
  void set_quantity(const double new_quantity); // TODO

  // POST: Returns the (private) nutrients
  Nutrients get_nutrients() const {
    return nutrients;
  }

  // POST: Prints ingredient, including name, quantity and nutrients
  void print(std::ostream& out) const {
    // NOTE: You don't need to understand the implementation
    out << std::fixed << std::setprecision(1)
        << name << " ("
        << quantity << "g) "
        << nutrients;
  }
};

// Output operator for Ingredient
std::ostream& operator<<(std::ostream& out, const Ingredient& ingredient) {
  ingredient.print(out);
  return out;
}
