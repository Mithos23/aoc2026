#include <algorithm>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <string>
#include <utility>
#include <vector>

int main(int argc, char *argv[])
{
   std::unordered_map<int, int> inMap;

   // open input file
   std::ifstream input("../../day1/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input, store number and count
   std::string str;
   while (std::getline(input, str)) {
      inMap[std::stoi(str)]++;
   }
   input.close();

   // sort by count
   std::vector<std::pair<int, int>> vec;
   for(auto it=inMap.begin(); it != inMap.end(); it++) {
      vec.push_back(std::make_pair(it->first,it->second));
   }
   std::sort(vec.begin(), vec.end(), [](auto lhs, auto rhs){return lhs.second > rhs.second;});

   // multiply the 3 numbers with largest/lowest count
   int idx = vec.size()-1;
   std::cout << vec[0].first*vec[1].first*vec[2].first << "\t" << vec[idx].first*vec[idx-1].first*vec[idx-2].first << "\n";

}