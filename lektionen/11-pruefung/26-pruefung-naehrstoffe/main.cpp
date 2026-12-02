#include <iostream>
#include <map>
#include <vector>
#include "Ingredient.hpp"
#include "Recipe.hpp"
#include "tasks.hpp"


    // Create a dataset of nutritional fats
std::map<std::string, Ingredient> facts { 
    {"butter", Ingredient("butter", 100, Nutrients(0, 1, 81))},
    {"egg", Ingredient("egg", 100, Nutrients(1, 13, 11))},
    {"sugar", Ingredient("sugar", 100, Nutrients(100, 0, 0))},
    {"flour", Ingredient("flour", 100, Nutrients(76, 10, 1))},
    {"pasta", Ingredient("pasta", 100, Nutrients(25, 5, 1))}, 
  };


// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content below
// ----------------------------------------------------------------------


template<typename K, typename V>
std::string print_map(std::map<K, V> const &m) {
  std::string s = "";
  for (auto const &pair: m) {
    s += pair.first + " ";
  }
  return s;
}

Ingredient* find_ingredient(std::string name) {
  auto search = facts.find(name);
  if (search != facts.end()) {
    return &search->second;
  }
  return nullptr;
}

void print_ingredient(Ingredient *ingredient) {
  if (ingredient != nullptr) {
    std::cout << (*ingredient);
  } else {
    std::cout << "Ingredient not found in the nutritional facts database\n";
  }
}

void print_ingredient(Ingredient *ingredient, double quantity) {
  if (ingredient != nullptr) {
    ingredient->set_quantity(quantity);
    std::cout << *ingredient;
  } else {
    std::cout << "Ingredient not found in the nutritional facts database\n";
  }
}

int main () {  
  const char* action = std::getenv("ACTION");
  std::string test_type;
  if (action == nullptr || std::string(action) != "test"){
    std::cout << "Choose the operation\n" 
              << "constructor: test the Nutrients constructor\n" 
              << "add: test the Nutrients operator+\n" 
              << "multiply: test the Nutrients operator*\n" 
              << "show: find an ingredient and display its reference nutritional values\n"
              << "quantity: compute the nutritional facts of an ingredient given a quantity\n"
              << "recipe: build a recipe and compute the total nutrients\n\n";
  }
  std::cin >> test_type;
  
  if (test_type == "constructor") {
    double carbs, proteins, fats;
    std::cin >> carbs >> proteins >> fats;
    std::cout << Nutrients(carbs, proteins, fats) << "\n";
  }
  else if (test_type == "add") {
    double carbs1, proteins1, fats1;
    double carbs2, proteins2, fats2;
    std::cin >> carbs1 >> proteins1 >> fats1;
    std::cin >> carbs2 >> proteins2 >> fats2;
    std::cout << Nutrients(carbs1, proteins1, fats1) + Nutrients(carbs2, proteins2, fats2) << "\n";
  }
  else if (test_type == "multiply") {
    double carbs, proteins, fats, factor;
    std::cin >> carbs >> proteins >> fats >> factor;
    std::cout << Nutrients(carbs, proteins, fats) * factor << "\n";
  }
  else if (test_type == "show") {
    std::string name;
    if (action == nullptr || std::string(action) != "test"){
      std::cout << "Enter an ingredient name [ " << print_map(facts) << "]:\n";
    }
    std::cin >> name;
    Ingredient* ingredient = find_ingredient(name);
    print_ingredient(ingredient);
    return 0;
  }
  else if (test_type == "quantity") {
    std::string name;
    double quantity;
    if (action == nullptr || std::string(action) != "test"){
      std::cout << "Enter an ingredient name and a quantity in grams separated by a space, e.g. 'pasta 80' \n";
      std::cout << "Valid ingredients [ " << print_map(facts) << "]\n";
    }
    std::cin >> name >> quantity;
    if (quantity <= 0) {
      std::cout << "Quantity must be greater than 0\n";
      return 0;
    }
    Ingredient* ingredient = find_ingredient(name);
    print_ingredient(ingredient, quantity);
    return 0;
  }
  else if (test_type == "recipe") {
    Recipe recipe;
    if (action == nullptr || std::string(action) != "test"){
      std::cout << "How many ingredients in the recipe?\n";
    }

    unsigned int n;
    std::cin >> n;
  
    while (n--) {
      if (action == nullptr || std::string(action) != "test"){
        std::cout << "Enter an ingredient name and a quantity in grams separated by a space\n";
      }
      std::string name;
      double quantity;
      std::cin >> name >> quantity;
      
      Ingredient* ingredient = find_ingredient(name);
      if (ingredient == nullptr) {
        std::cout << "Invalid ingredient name\n";
        return 0;
      }
      if (quantity <= 0) {
        std::cout << "Quantity must be greater than 0\n";
        return 0;
      }
      ingredient->set_quantity(quantity);
      recipe.add(*ingredient);
    }
    
    std::cout << recipe << "\n";
  }
  else {
    std::cout << "Invalid command.\n";
  }
  

  return 0;
}
