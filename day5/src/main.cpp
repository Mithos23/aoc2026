#include <algorithm>
#include <functional>
#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>
#include <ranges>

std::function<void (int&)> appendA(char a) {
   return [a](int &value) {
      int newval = std::stoi(std::to_string(value) += a);
      if (newval < 10000) {
         value = newval;
      }
   };
}

std::function<void (int&)> timesA(char a) {
   return [a](int &value) {
      int newval = value*(a - '0');
      if (newval < 10000) {
         value = newval;
      }
   };
}

std::function<void (int&)> divA(char a) {
   return [a](int &value) {
      int newval = value/(a - '0');
      if (newval < 10000) {
         value = newval;
      }
   };
}

std::function<void (int&)> replaceA(char a, char b) {
   return [a, b](int &value) {
      std::string temp = std::to_string(value);
      std::replace(temp.begin(), temp.end(), a, b);
      int newval = std::stoi(temp);
      if (newval < 10000) {
         value = newval;
      }
   };
}

std::function<void (int&)> oct() {
   return [](int &value) {
      int cond = value;
      std::string temp;
      while (cond) {
         temp += std::to_string(cond%8);
         cond/=8;
      }
      std::reverse(temp.begin(), temp.end());
      if (!temp.empty()) {
         int newval = std::stoi(temp);

         if (newval < 10000) {
            value = newval;
         }

      } else {
         value = 0;
      }
   };
}

std::function<void (int&)> bksp() {
   return [](int &value) {
      std::string temp = std::to_string(value);
      if (temp.size() > 1) {
         temp.pop_back();
      } else {
         temp = "0";
      }
      int newval = std::stoi(temp);
      if (newval < 10000) {
         value = newval;
      }
   };
}

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day5/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   int sum = 0;
   std::vector<std::function<void (int&)>> instructions;
   while (std::getline(input, str)) {
      for (int i=0; i<str.size(); i++) {
         if (str[i] == '[') {
            char instruction = str[i+1];
            if (instruction >= '0' && instruction <= '9') {
               if (str[i+2] == ']') {
                  instructions.push_back(appendA(instruction));
                  i+=3;

               } else if (str[i+2] == '-' && str[i+3] == '>' && str[i+4] >= '0' && str[i+4] <= '9' && str[i+5] == ']') {
                  instructions.push_back(replaceA(instruction, str[i+4]));
                  i+=6;

               } else {
                  std::cerr << "Invalid data!";
                  return 1;
               }

            } else if (instruction == '*') {
               instructions.push_back(timesA(str[i+2]));
               i+=4;

            } else if (instruction == '/') {
               instructions.push_back(divA(str[i+2]));
               i+=4;

            } else if (instruction == 'o') {
               instructions.push_back(oct());
               i+=5;

            } else if (instruction == 'b') {
               instructions.push_back(bksp());
               i+=6;
            } 

         } else if (str[i] != ' ') {
            std::cerr << "Invalid data!";
            return 1;
         }
      }
   }
   input.close();

   // add empty function for no button press
   instructions.push_back([](int &value){});

   int accumulator = 0;
   std::unordered_set<int> results;

   for (auto funcs : std::views::cartesian_product(instructions, instructions, instructions)) {
      int result = 0;
      std::apply([&result](auto&&... args) {(( args(result) ), ...);}, funcs);
      if (results.insert(result).second) {
         accumulator += result;
      }
      
   }

   std::cout << "Part 1:\n" << "Number of distinct results: " << results.size() << "\n" << "Sum of distinct results: " << accumulator << "\n";

   // part 2
   results.clear();
   results.insert(0);
   std::queue<int> queue;
   queue.push(0);
   accumulator = 0;

   while (!queue.empty()) {
      for(auto instruction : instructions) {
         int result = queue.front();
         instruction(result);
         if(results.insert(result).second) {
            queue.push(result);
            accumulator += result;
         };
      }
      queue.pop();
   }

   std::cout << "Part 2:\n" << "Number of distinct results: " << results.size() << "\n" << "Sum of distinct results: " << accumulator << "\n";
}

