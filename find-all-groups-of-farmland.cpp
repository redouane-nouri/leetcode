/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<vector<int>> findFarmland(vector<vector<int>> &land) {
    const int M = land.size(), N = land[0].size();
    vector<vector<int>> ans;

    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        if (land[i][j] == 1 && (i == 0 || land[i - 1][j] == 0) &&
            (j == 0 || land[i][j - 1] == 0)) {
          int r = i, c = j;

          while (c + 1 < N && land[i][c + 1] == 1)
            ++c;

          while (r + 1 < M && land[r + 1][j] == 1)
            ++r;

          ans.push_back({i, j, r, c});
        }
      }
    }

    return ans;
  }
};
