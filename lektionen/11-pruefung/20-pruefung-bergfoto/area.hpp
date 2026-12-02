#pragma once
//  PRE: mountain is a non-empty vector
//       position is a valid index in that vector
// POST: returns the number of consecutive tiles strictly to the left of position 
//       which are at least as high as the mountain at the given position 
unsigned int look_left(unsigned int position, std::vector<unsigned int>& mountain){
  
  // TODO: Task 1

  return -1;  
}

//  PRE: mountain is a non-empty vector
//       position is a valid index in that vector
// POST: returns the number of consecutive tiles strictly to the right of position 
//       which are at least as high as the mountain at the given position 
unsigned int look_right(unsigned int position, std::vector<unsigned int>& mountain){
  
  // TODO: Task 2

  return -1;  
}

//  PRE: mountain is a non-empty vector
//       position is a valid index in that vector
// POST: returns the area of the largest rectangle, using the height of the given 
//       position and including that index. Reuse of the functions look_left and 
//       look_right is suggested for this.
unsigned int mountain_area(unsigned int position, std::vector<unsigned int>& mountain){
  
  // TODO: Task 3 (may want to use 1+2)

  return -2;
}

// PRE: mountain is a non-empty vector
// POST: Returns the area of the biggest possible rectangular picture that can 
//        be taken of the mountain, such that the picture only includes the 
//        mountain and no sky in the background.
unsigned int max_mountain_area(std::vector<unsigned int>& mountain){
  
  // TODO: Task 4 (may want to use 1-3)

  return -2;
}
