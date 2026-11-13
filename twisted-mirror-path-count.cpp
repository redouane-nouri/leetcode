/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  static constexpr int MOD = 1e9 + 7;

public:
  int uniquePaths(vector<vector<int>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    vector dp(M, vector<array<int, 2>>(N, {0, 0}));

    dp[0][0][0] = 1;

    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        if (i > 0)
          if (grid[i - 1][j] == 0)
            dp[i][j][0] = (dp[i - 1][j][0] + dp[i - 1][j][1]) % MOD;
          else
            dp[i][j][0] = dp[i - 1][j][1];

        if (j > 0)
          if (grid[i][j - 1] == 0)
            dp[i][j][1] = (dp[i][j - 1][0] + dp[i][j - 1][1]) % MOD;
          else
            dp[i][j][1] = dp[i][j - 1][0];
      }
    }

    return (dp[M - 1][N - 1][0] + dp[M - 1][N - 1][1]) % MOD;
  }
};
