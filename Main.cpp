#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <queue>
#include <algorithm>
#include <iomanip> // For formatting

using namespace std;

// Function to perform the Gale-Shapley algorithm
void GaleShapleyAlgorithm(map<string, vector<string>>& queens, map<string, vector<string>>& kings) {
   map<string, string> stableMarriage;   // Final pairings (King -> Queen)
   map<string, string> reverseMarriage; // Reverse pairings (Queen -> King)
   queue<string> freeQueens;            // Queue of Queens who are not yet paired
   map<string, int> queenProposalIndex; // Track each Queen's current proposal index

   // Add all Queens to the free list
   for (const auto& q : queens) {
      freeQueens.push(q.first);
      queenProposalIndex[q.first] = 0;
   }

   int round = 1;

   // Perform the Gale-Shapley algorithm
   while (!freeQueens.empty()) {
      cout << "\nRound " << round++ << "\n\n";

      // Display Queens' proposals and Kings' engagements
      cout << "Queens proposal to:\n(";
      queue<string> tempQueue = freeQueens;
      while (!tempQueue.empty()) {
         cout << tempQueue.front();
         tempQueue.pop();
         if (!tempQueue.empty()) cout << ", ";
      }
      cout << ")\n\n";

      cout << "Kings engaged to:\n";
      for (const auto& king : kings) {
         cout << king.first << " -> ";
         cout << (stableMarriage.find(king.first) != stableMarriage.end() ? stableMarriage[king.first] : "None") << "\n";
      }
      cout << "\n";

      string queen = freeQueens.front();
      freeQueens.pop();

      // Get the Queen's next preference
      int& index = queenProposalIndex[queen];
      if (index < queens[queen].size()) {
         string king = queens[queen][index++];
         cout << queen << " proposes to " << king << ".\n";

         if (stableMarriage.find(king) == stableMarriage.end()) {
            stableMarriage[king] = queen;
            reverseMarriage[queen] = king;
            cout << king << " accepts " << queen << " because he is free.\n";
         }
         else {
            string currentQueen = stableMarriage[king];
            vector<string>& kingPreferences = kings[king];
            auto itCurrent = find(kingPreferences.begin(), kingPreferences.end(), currentQueen);
            auto itNew = find(kingPreferences.begin(), kingPreferences.end(), queen);

            if (itNew < itCurrent) {
               stableMarriage[king] = queen;
               reverseMarriage[queen] = king;
               reverseMarriage.erase(currentQueen);
               freeQueens.push(currentQueen);
               cout << king << " rejects " << currentQueen << " and accepts " << queen << ".\n";
            }
            else {
               cout << king << " rejects " << queen << " (prefers " << currentQueen << ").\n";
               freeQueens.push(queen);
            }
         }
      }
   }

   // Output the final pairings
   cout << "\nFinal Pairings:\n";
   for (const auto& match : stableMarriage) {
      cout << match.first << " is matched with " << match.second << ".\n";
   }
}

int main() {
   map<string, vector<string>> queens = {
       {"QS", {"KS", "KD", "KH", "KC"}},
       {"QH", {"KC", "KD", "KS", "KH"}},
       {"QD", {"KS", "KC", "KD", "KH"}},
       {"QC", {"KS", "KC", "KD", "KH"}}
   };

   map<string, vector<string>> kings = {
       {"KH", {"QD", "QH", "QC", "QS"}},
       {"KS", {"QD", "QH", "QC", "QS"}},
       {"KC", {"QS", "QD", "QH", "QC"}},
       {"KD", {"QH", "QD", "QS", "QC"}}
   };

   GaleShapleyAlgorithm(queens, kings);
   return 0;
}
