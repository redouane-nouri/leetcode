/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  int climbStairs(int n, vector<int> &costs) {
    int prev1 = 0, prev2 = 0, ans = 0;

    for (int i = 0; i < n; ++i) {
      int best = min({ans + 1, prev2 + 4, prev1 + 9}) + costs[i];
      prev1 = prev2, prev2 = ans, ans = best;
    }

    return ans;
  }
};
