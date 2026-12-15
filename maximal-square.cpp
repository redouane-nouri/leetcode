/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int maximalSquare(vector<vector<char>> &matrix) {
    const int M = matrix.size(), N = matrix[0].size();
    vector<int> prev(N + 1, 0), curr(N + 1, 0);

    int ans = 0;

    for (int i = 1; i <= M; ++i) {
      for (int j = 1; j <= N; ++j)
        if (matrix[i - 1][j - 1] == '1')
          curr[j] = 1 + min({prev[j], prev[j - 1], curr[j - 1]}),
          ans = max(ans, curr[j]);
        else
          curr[j] = 0;

      swap(prev, curr);
    }

    return ans * ans;
  }
};
