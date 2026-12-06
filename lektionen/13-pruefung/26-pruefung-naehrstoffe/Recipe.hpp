#pragma once
#include <iostream>
#include <iomanip>
#include "Ingredient.hpp"


// A Recipe object represents a collection of Ingredients
class Recipe {
  std::vector<Ingredient> ingredients;

public:

  // POST: Returns a Nutrients object representing the total nutrients
  //       of the recipe, computes as a sum of the nutrients of each ingredient.
  Nutrients compute_nutrients() const; // TODO
  
  // PRE: a valid Ingredient
  // POST: add the ingredient to the `ingredients` vector
  void add(Ingredient ingredient) {
    ingredients.push_back(ingredient);
  }
  
  // POST: Prints the Recipe to the given out-stream.
  void print(std::ostream& out) const {
    // NOTE: You don't need to understand the implementation
    out << std::fixed << std::setprecision(1)
        << "Recipe nutrients: "
        << compute_nutrients();
  }

};


// Output operator for Recipe
std::ostream& operator<<(std::ostream& out, const Recipe& recipe) {
  recipe.print(out);
  return out;
}
