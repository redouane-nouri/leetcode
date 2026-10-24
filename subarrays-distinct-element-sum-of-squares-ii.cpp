/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class BIT {
  int n;
  vector<ll> diffs, weightedDiffs;

  static int lowbit(const int &i) { return i & -i; }

  void add(int i, const ll &delta) {
    const ll WEIGHT = i;

    while (i <= n)
      diffs[i] += delta, weightedDiffs[i] += WEIGHT * delta, i += lowbit(i);
  }

  ll prefix(int i) const {
    const ll WEIGHT_PLUS = i + 1;

    ll s1 = 0, s2 = 0;

    while (i > 0)
      s1 += diffs[i], s2 += weightedDiffs[i], i -= lowbit(i);

    return WEIGHT_PLUS * s1 - s2;
  }

public:
  BIT(const int &N) : n(N), diffs(N + 2), weightedDiffs(N + 2) {}

  void add(const int &l, const int &r, const ll &delta) {
    assert(0 <= l && l <= r && r < n);

    add(l + 1, delta);
    add(r + 2, -delta);
  }

  ll query(const int &l, const int &r) const {
    assert(0 <= l && l <= r && r < n);

    return prefix(r + 1) - prefix(l);
  }
};

class Solution {
  static constexpr int MOD = 1e9 + 7;

public:
  int sumCounts(vector<int> &nums) {
    const int N = nums.size();

    BIT bit(N);
    unordered_map<int, int> last;

    ll curr = 0, ans = 0;

    for (int i = 0; i < N; i++) {
      const auto it = last.find(nums[i]);
      const int j = (it == last.end() ? -1 : it->second) + 1;

      const ll q = bit.query(j, i);

      curr = (curr + 2 * q + (i - j + 1)) % MOD;
      ans = (ans + curr) % MOD;

      bit.add(j, i, 1);
      last[nums[i]] = i;
    }

    return ans;
  }
};
