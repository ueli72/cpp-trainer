#pragma once

//PRE:  A given non-negative integer array of size n, containing the heights of the buildings in the line from left to right and an empty integer vector resuls
//POST: returns a list of indices (0-indexed) of buildings that have a sea view
std::vector<int> buildings_sea_view(const std::vector<int>& heights);


//PRE:  A given non-negative integer array of size n, containing the heights of the buildings in the line from left to right and an empty integer vector resuls
//POST: returns a list of indices (0-indexed) of buildings that have a beach view
std::vector<int> buildings_beach_view(const std::vector<int>& heights);