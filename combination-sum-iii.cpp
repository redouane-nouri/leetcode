/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  int sz;
  vector<vector<int>> ans;
  vector<int> curr;

  void backtrack(int start, int n) {
    if (curr.size() == sz || n < 0) {
      if (!n)
        ans.push_back(curr);

      return;
    }

    for (int i = start; i <= 9; ++i) {
      curr.push_back(i);
      backtrack(i + 1, n - i);
      curr.pop_back();
    }
  }

public:
  vector<vector<int>> combinationSum3(int k, int n) {
    sz = k;
    backtrack(1, n);
    return ans;
  }
};
