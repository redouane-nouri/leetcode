/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
  static constexpr ll MOD = 1e9 + 7, BASE = 1e5 + 1;

public:
  int smallestUniqueSubarray(vector<int> &nums) {
    const int N = nums.size();

    vector<ll> hsh(N + 1), pow(N + 1);
    hsh[0] = 0, pow[0] = 1;

    for (int i = 0; i < N; ++i) {
      hsh[i + 1] = (hsh[i] * BASE + nums[i]) % MOD;
      pow[i + 1] = (pow[i] * BASE) % MOD;
    }

    const auto check = [&](const int &len) {
      unordered_map<ll, int> cnt;

      for (int i = 0; i + len <= N; ++i)
        ++cnt[(hsh[i + len] - hsh[i] * pow[len] % MOD + MOD) % MOD];

      for (const auto &[k, v] : cnt)
        if (v == 1)
          return true;

      return false;
    };

    int l = 1, r = N;
    while (l < r) {
      int m = l + (r - l >> 1);

      check(m) ? r = m : l = m + 1;
    }

    return l;
  }
};
