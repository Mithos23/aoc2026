#include <fstream>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_set>

int main(int argc, char *argv[])
{
   // open input file
   std::ifstream input("../../day3/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   std::getline(input, str);

   int n = str.size();
   std::unordered_set<int> possibleSquares[n][n];
   std::unordered_set<int> treeCoords;
   int i = 0;
   do {
      std::unordered_set<int> squaresInRow;

      // check all trees in a row in reverse order
      for (int j=n-1; j>=0; j--) {
         if (str[j] == '#') {
            possibleSquares[i][j].insert(squaresInRow.begin(), squaresInRow.end());
            squaresInRow.insert(j);

            // part 2
            treeCoords.insert(i*n+j);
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

   // part 2
   squareCount = 0;
   auto it = treeCoords.begin();
   while (it != treeCoords.end()) {
      int index1 = *it;
      for (int index2 : treeCoords | std::views::drop(1)) {
         int xdistance = index2%n - index1%n;
         int ydistance = index2/n - index1/n;
         
         int index3 = index1 + xdistance*n-ydistance;
         int index4 = index3 + xdistance+ydistance*n;
         // check bounds by checking if the x shift changed rows
         if ((index1 + xdistance*n)/n != index3/n || (index3 + ydistance*n)/n != index4/n) {
            // out of bounds
            continue;
         }
         if (treeCoords.contains(index3) && treeCoords.contains(index4) ) {
            squareCount++;
         }
      }
      treeCoords.erase(it++);
   }
   std::cout << squareCount << "\n";
}