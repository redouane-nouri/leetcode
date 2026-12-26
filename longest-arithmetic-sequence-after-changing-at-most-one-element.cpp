/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int longestArithmetic(vector<int> &nums) {
    const int N = nums.size();
    vector<pair<int, int>> pref(N), suff(N);
    int ans = 1;

    pref[0] = suff[N - 1] = {1, 0};

    for (int i = 1; i < N; ++i) {
      int diff = nums[i] - nums[i - 1];
      const auto &[prefLen, prefDiff] = pref[i - 1];

      pref[i] = {prefDiff == diff ? prefLen + 1 : 2, diff};

      ans = max(ans, pref[i].first);
    }

    if (ans++ == N)
      return N;

    for (int i = N - 2; i >= 0; --i) {
      int diff = nums[i + 1] - nums[i];
      const auto &[suffLen, suffDiff] = suff[i + 1];

      suff[i] = {suffDiff == diff ? suffLen + 1 : 2, diff};
    }

    for (int i = 1; i < N - 1; ++i) {
      int diff = nums[i + 1] - nums[i - 1];

      if (diff & 1)
        continue;

      diff >>= 1;

      const auto &[prefLen, prefDiff] = pref[i - 1];
      const auto &[suffLen, suffDiff] = suff[i + 1];

      if (prefDiff == diff)
        ans = max(ans, prefLen + 2);

      if (suffDiff == diff)
        ans = max(ans, suffLen + 2);

      if (prefDiff == diff && suffDiff == diff)
        ans = max(ans, prefLen + suffLen + 1);
    }

    return ans;
  }
};
