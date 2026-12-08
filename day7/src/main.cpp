#include <cassert>
#include <iostream>
#include <ranges>
#include <fstream>
#include <stack>
#include <string>
#include <unordered_map>
#include <utility>

template <typename T,typename U>                                                   
std::pair<T,U> operator+(const std::pair<T,U> & l,const std::pair<T,U> & r) {   
    return {l.first+r.first,l.second+r.second};                                    
}
template <typename T,typename U>                                                   
std::pair<T,U> operator-(const std::pair<T,U> & l,const std::pair<T,U> & r) {   
    return {l.first-r.first,l.second-r.second};                                    
} 
template <typename T>                                                   
std::pair<T,T> operator/(const std::pair<T,T> & l, const T r) {   
    return {l.first/r,l.second/r};                                    
} 

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day7/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   std::unordered_map<std::string, std::pair<std::string, std::string>> betweenMap;
   std::unordered_map<std::string, std::pair<int, int>> locationMap;
   std::unordered_map<std::string, std::pair<std::string, std::pair<int, int>>> relativeLocationMap;
   while (std::getline(input, str)) {
      auto view = str | std::views::split(' ');
      auto it = std::ranges::begin(view);

      std::string location = std::ranges::to<std::string>(*it++);

      // skip the "is"
      it++;

      // "at", "between" or coords
      std::string token1 = std::ranges::to<std::string>(*it++);
      if (token1 == "at") {
         auto coords = *it++ | std::views::split(',');
         auto coordsIt = std::ranges::begin(coords);
         int xcoord = std::stoi(std::ranges::to<std::string>(*coordsIt++));
         int ycoord = std::stoi(std::ranges::to<std::string>(*coordsIt++));
         locationMap.insert({location, {xcoord, ycoord}});

      } else if (token1 == "between") {
         std::string a = std::ranges::to<std::string>(*it++);
         // skip "and"
         it++;
         std::string b = std::ranges::to<std::string>(*it++);
         betweenMap.insert({location, {a,b}});

      } else {
         auto coords = token1 | std::views::split(',');
         auto coordsIt = std::ranges::begin(coords);
         int xcoord = std::stoi(std::ranges::to<std::string>(*coordsIt++));
         int ycoord = std::stoi(std::ranges::to<std::string>(*coordsIt++));
         // skip "from"
         it++;
         std::string relativeLocation = std::ranges::to<std::string>(*it++);
         relativeLocationMap.insert({location,{relativeLocation, {xcoord, ycoord}}});
      }

      if(it != view.end()) {
         std::cout << "Invalid line. Check your input data!\n" << str << "\n";
      }
   }
   input.close();

   std::stack<std::string> toFind;
   toFind.push("SHOVEL");
   while (!toFind.empty()) {
      if (locationMap.contains(toFind.top())) {
         toFind.pop();
      } else if (relativeLocationMap.contains(toFind.top())) {
         auto relativeLocation = relativeLocationMap[toFind.top()];
         if (!locationMap.contains(relativeLocation.first)) {
            toFind.push(relativeLocation.first);
         } else {
            auto relativeCoords = relativeLocation.second;

            locationMap.insert({toFind.top(),locationMap[relativeLocation.first]+relativeCoords});
            toFind.pop();
         }
      } else if (betweenMap.contains(toFind.top())) {
         auto nodes = betweenMap[toFind.top()];
         if (!locationMap.contains(nodes.first)) {
            toFind.push(nodes.first);
         } else if (!locationMap.contains(nodes.second)) {
            toFind.push(nodes.second);
         } else {
            auto firstCoords = locationMap[nodes.first];
            auto secondCoords = locationMap[nodes.second];
            locationMap.insert({toFind.top(), (firstCoords-secondCoords)/2+secondCoords});
            toFind.pop();
         }
      } else {
         std::cout << "Why must you be so cruel?\n";
         break;
      }
   }

   auto shovel = locationMap["SHOVEL"];
   std::cout << "SHOVEL is at " << shovel.first << "," << shovel.second << "\n";
}