#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ranges>
#include <string>

std::string calculatePassword (std::string seed, long start, int length) {
   long seedlength = start+length;
   int n = 0;
   while (n < seedlength) {
      std::string segment = seed.substr(n, n+1);
      std::reverse(segment.begin(), segment.end());
      std::move(segment.begin(), segment.end(), std::back_inserter(seed));
      n++;
   }
   return seed.substr(start, length);
}

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day8/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   std::string seed;
   int start, length;
   while (std::getline(input, str)) {
      auto view = str | std::views::split(' ');
      auto it = std::ranges::begin(view);
      const std::string token = std::ranges::to<std::string>(*it++);

      if (token == "Seed:") {
         seed = std::ranges::to<std::string>(*it++);
      } else if (token == "Password") {
         const std::string token2 = std::ranges::to<std::string>(*it++);
         if (token2 == "start:") {
            start = std::stoi(std::ranges::to<std::string>(*it++));
         } else if (token2 == "length:") {
            length = std::stoi(std::ranges::to<std::string>(*it++));
         } else {
            std::cout << "Invalid line. Check your input data!\n" << str << "\n";
         }
      } else {
         std::cout << "Invalid line. Check your input data!\n" << str << "\n";
      }
   }
   input.close();

   // zero indexing
   start -= 1;

   std::string password1 = calculatePassword(seed, start, length);
   std::cout << "Password: " << password1 << "\n";
}