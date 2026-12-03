#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day3/input.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   std::getline(input, str);

   int n = str.size();
   std::unordered_set<int> possibleSquares[n][n];
   int i = 0;
   do {
      std::unordered_set<int> squaresInRow;

      // check all trees in a row in reverse order
      for (int j=n-1; j>=0; j--) {
         if (str[j] == '#') {
            possibleSquares[i][j].insert(squaresInRow.begin(), squaresInRow.end());
            squaresInRow.insert(j);
         }
      }

      i++;
   } while (std::getline(input, str));
   input.close();

   int squareCount = 0;
   for (int i=0; i<n-1; i++) {
      for (int j=0; j<n-1; j++) {
         for (int treePos : possibleSquares[i][j]) {
            int distance = treePos-j;
            if (i+distance < n && possibleSquares[i+distance][j].count(treePos)) {
               squareCount++;
            }
         }
      }
   }

   std::cout << squareCount << "\n";
}