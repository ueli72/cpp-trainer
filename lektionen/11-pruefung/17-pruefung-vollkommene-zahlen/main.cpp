#include <iostream>
#include <istream>
#include <vector>
#include <algorithm>
#include "task.h"

// ----------------------------------------------------------------------
// NOTE: You most likely don't need to read and understand
// the content of this file
// ----------------------------------------------------------------------

int main(){
  std::cout << std::boolalpha;
  std::cout << "Enter a possible perfect number: ";
  unsigned int num;
  std::cin >> num;
  std::vector<unsigned int> factors = perfect_number(num);
  const char marker = '|';
  
  
  if(factors.size()){
    std::sort(factors.begin(),factors.end());
    std::cout << marker << num << " = " << factors.at(0);
    for(unsigned int i = 1 ; i < factors.size(); i++){
      std::cout<<"+"<<factors.at(i);
    }
    
    std::cout << marker<<std::endl;
  }else{
    std::cout << marker << num << " is not a perfect number" << marker<<std::endl;
  }
  
  
  
  return 0;
}

