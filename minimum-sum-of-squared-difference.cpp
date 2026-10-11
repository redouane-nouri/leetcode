/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
  static constexpr int MX = 1e5;

public:
  long long minSumSquareDiff(vector<int> &nums1, vector<int> &nums2, int k1,
                             int k2) {
    const int N = nums1.size();
    int k = k1 + k2;
    ll tot = 0;
    vector<int> cnt(MX + 1, 0);

    for (int i = 0; i < N; ++i) {
      int d = abs(nums1[i] - nums2[i]);
      ++cnt[d];
      tot += d;
    }

    if (tot <= k)
      return 0;

    for (int v = MX; v > 0 && k > 0; --v) {
      if (!cnt[v])
        continue;

      if (cnt[v] <= k) {
        cnt[v - 1] += cnt[v];
        k -= cnt[v];
        cnt[v] = 0;
      } else {
        cnt[v] -= k;
        cnt[v - 1] += k;
        k = 0;
      }
    }

    ll ans = 0;
    for (int v = 1; v <= MX; ++v)
      ans += 1LL * cnt[v] * v * v;

    return ans;
  }
};
