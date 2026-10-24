/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
  static constexpr int MOD = 1e9 + 7;

public:
  int maxSum(vector<int> &nums, int k) {
    vector<int> cnt(30, 0);

    for (const int &x : nums)
      for (int i = 0; i < 30; ++i)
        if (x & 1 << i)
          ++cnt[i];

    ll ans = 0;

    for (int i = 1; i <= k; ++i) {
      int x = 0;

      for (int i = 29; i >= 0; --i)
        if (cnt[i])
          x |= 1 << i, --cnt[i];

      ans = (ans + 1LL * x * x) % MOD;
    }

    return ans;
  }
};
