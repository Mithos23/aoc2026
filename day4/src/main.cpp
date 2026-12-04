#include <iostream>
#include <fstream>

void getLowestInstructions (std::string& str, int& sum) {
   bool success;
   // try with strings from size 1..n
   for (int mod = 1; mod<str.size(); mod++) {
      char result[str.size()];
      success = true;

      // construct a substring of size mod without overlapping different characters
      for (int i=0; i<str.size(); i++) {
         if (str[i] != '?') {
            if (result[i % mod] && result[i % mod] != str[i]) {
               success = false;
               break;
            } else {
               result[i % mod] = str[i];
            }
         }
      }

      if (success) {
         std::cout << "Lowest amount of instructions: "  << mod << "\n";
         sum += mod;
         break;
      }
   }

   if (!success) {
      std::cout << "Lowest amount of instructions: "  << str.size() << "\n";
      sum += str.size();
   }
}

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day4/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   std::string fullBarcode;
   int sum = 0;
   while (std::getline(input, str)) {
      getLowestInstructions(str, sum);
      // assemble barcode for part 2
      fullBarcode.append(str);
   }
   input.close();

   std::cout << "Sum of the lowest amount of instructions: "  << sum << "\n";

   // part 2
   getLowestInstructions(fullBarcode, sum);
}