/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<string> createGrid(int m, int n) {
    vector<string> ans(m, string(n, '#'));

    fill(ans[0].begin(), ans[0].end(), '.');

    for (int i = 1; i < m; ++i)
      ans[i][n - 1] = '.';

    return ans;
  }
};
