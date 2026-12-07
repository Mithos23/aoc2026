#include <cmath>
#include <iostream>
#include <fstream>
#include <queue>
#include <ranges>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Graph {
   public:
      void addNodeAndEdgesBidirectional(int node, int *edges, int size) {
         for(int i : std::views::indices(size)) {
            _adjlist[node].insert(edges[i]);
            _adjlist[edges[i]].insert(node);
         }
      }

      int getMiddleElementInGrid() {
         std::unordered_map<int, int> candidates;
         int corners = 0;
         int middleDist = static_cast<int>(std::sqrt(_adjlist.size())-1);
         int max = 0;
         for (auto entry : _adjlist) {
            // do a full bfs on every corner
            if (entry.second.size() <= 2) {
               std::queue<std::pair<int, int>> bfsQueue;
               std::unordered_set<int> visited;
               bfsQueue.push({entry.first, 0});
               visited.insert(entry.first);
               while (!bfsQueue.empty()) {

                  // save candidates for middle diagonal
                  if (bfsQueue.front().second == middleDist) {
                     candidates[bfsQueue.front().first]++;

                     // exit if we found the middle element
                     if (candidates[bfsQueue.front().first] > 2) {
                        return bfsQueue.front().first;
                     }
                  }

                  for(int edge : _adjlist[bfsQueue.front().first]) {
                     //only perform bfs until middle diagonal
                     if (!visited.contains(edge) && bfsQueue.front().second+1 <= middleDist) {
                        bfsQueue.push({edge, bfsQueue.front().second+1});
                        visited.insert(edge);
                     }
                  }
                  bfsQueue.pop();
               }
               corners++;
            }
         }
         return -1;
      }

   private:
      std::unordered_map<int, std::unordered_set<int>> _adjlist;
};

int main(int argc, char *argv[])
{
   Graph graph;
   // open input file
   std::ifstream input("../../day6/testinput.txt");
   if (!input.is_open()) {
        std::cerr << "Error opening the file!";
        return 1;
   }

   // read input
   std::string str;
   while (std::getline(input, str)) {
      auto view = str | std::views::split('-');
      auto it = std::ranges::begin(view);

      int node = std::stoi(std::ranges::to<std::string>(*it++));

      std::vector<int> edges;
      for (auto edgeView : *it | std::views::split(',')) {
         edges.push_back(std::stoi(std::ranges::to<std::string>(edgeView)));
      }


      graph.addNodeAndEdgesBidirectional(node, edges.data(), edges.size());
   }
   input.close();

   std::cout << graph.getMiddleElementInGrid() << '\n';
}