#pragma once
#include "Ingredient.hpp"
#include "Nutrients.hpp"


// ==========================================
//        Nutrients class methods
// ==========================================


// POST: Constructs the Nutrients object, setting its private members
Nutrients::Nutrients(double carbs_, double proteins_, double fats_) {
 // TODO
}

// PRE: a valid Nutrients object `other`
// POST: Returns a new Nutrients object, where `carbs`, `proteins`, and `fats`
//       are each the sum of the corresponding values in `this` and `other`.
//       E.g. Nutrients {carbs: 1, proteins: 2, fats: 3} + 
//            Nutrients {carbs: 3, proteins: 2, fats: 5} =
//            Nutrients {carbs: 4, proteins: 4, fats: 8}

Nutrients Nutrients::operator+(const Nutrients& other) const {
  // TODO
}

// PRE: a factor > 0
// POST: Returns a new Nutrients object, where `carbs`, `proteins`, and `fats`
//       are each the product of the original value by factor.
//       E.g. Nutrients {carbs: 1, proteins: 2, fats: 3} * 2 =
//            Nutrients {carbs: 2, proteins: 4, fats: 6}
Nutrients Nutrients::operator*(const double factor) const {
 // TODO
}



// ==========================================
//       Ingredient class methods
// ==========================================

// PRE: a `new_quantity` value, strictly greater than 0.
// POST: update the `quantity` and `nutrients` values of the Ingredient instance
//       to reflect the new quantity.
void Ingredient::set_quantity(const double new_quantity) {
  // TODO
}


// ==========================================
//           Recipe class methods
// ==========================================

// POST: Returns a Nutrients object representing the total nutrients
//       of the recipe, computes as a sum of the nutrients of each ingredient.
Nutrients Recipe::compute_nutrients() const {
  // TODO
}
