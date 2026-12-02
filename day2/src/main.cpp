#include <iostream>
#include <string_view>
#include <unordered_map>
#include "input.h"
#include "testinput.h"

int main(int argc, char *argv[])
{
   const std::unordered_map<char, int> distanceMap{{'r', 0}, 
                                                   {'o', 1},
                                                   {'y', 2},
                                                   {'g', 3},
                                                   {'b', 4},
                                                   {'v', 5}};

   std::unordered_map<char, int> countMap{{'r', 0}, 
                                          {'o', 0},
                                          {'y', 0},
                                          {'g', 0},
                                          {'b', 0},
                                          {'v', 0}};

   // part 1
   int position = 0;
   int distance = 0;
   for (char c : testinput1) {
      int destination = distanceMap.at(c);
      // use modulo on negative numbers to calculate current distance
      int cur_distance = (((destination - position) % 6) + 6) % 6;

      // account for current distance of 0
      if(cur_distance) {
         distance += cur_distance;
      } else {
         distance += 6;
      }

      position = destination;

      // count for part 2
      countMap.at(c)++;
   }

   std::cout << "Regular distance: " << distance << "\n";

   // part 2
   int reordered_distance = 0;
   int excess = 0;
   std::string_view order{"rvbgyo"};

   // account for starting at r
   if (countMap.at('r')) {
      reordered_distance++;
   }

   // loop over waypoints in reverse order to get the max distance
   // the excess variable is used to track entries we skip, in order to count the correct distance to waypoints of the next color
   for (char c : order) {
      if(countMap.at(c)) {
         reordered_distance += 5 + 6*(countMap.at(c)-1) - excess;
         excess = 0;
      } else {
         excess++;
      }
   }

   std::cout << "Reordered distance: " << reordered_distance << "\n";
}