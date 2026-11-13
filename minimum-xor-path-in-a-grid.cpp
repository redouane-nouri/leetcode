/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minCost(vector<vector<int>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    vector<bitset<1024>> prev(N), curr(N);

    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        const int &V = grid[i][j];

        curr[j].reset();

        if (i == 0 && j == 0) {
          curr[0].set(V);
          continue;
        }

        bitset<1024> src;

        if (i > 0)
          src |= prev[j];

        if (j > 0)
          src |= curr[j - 1];

        for (int x = 0; x < 1024; ++x)
          if (src[x])
            curr[j].set(x ^ V);
      }

      swap(prev, curr);
    }

    for (int x = 0; x < 1024; ++x)
      if (prev[N - 1][x])
        return x;

    return -1;
  }
};
