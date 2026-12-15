/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int countPyramids(vector<vector<int>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    vector<int> prev(N + 2), curr(N + 2);
    int ans = 0;

    const auto count = [&](int start, int end, int step) {
      fill(prev.begin(), prev.end(), -1);
      fill(curr.begin(), curr.end(), -1);

      for (int i = start; i != end; i += step) {
        for (int j = 1; j <= N; ++j) {
          if (grid[i][j - 1]) {
            curr[j] = min({prev[j - 1], prev[j], prev[j + 1]}) + 1;
            ans += curr[j];
          } else {
            curr[j] = -1;
          }
        }
        swap(prev, curr);
      }
    };

    count(M - 1, -1, -1);
    count(0, M, 1);

    return ans;
  }
};
