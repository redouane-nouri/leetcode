/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>
#include <climits>

using namespace std;
using ll = long long;

class Solution {
public:
  ll minimumCost(vector<int> &nums, vector<int> &cost, int k) {
    const int N = nums.size();
    vector<int> psn(N + 1), psc(N + 1);

    psn[0] = psc[0] = 0;

    for (int i = 0; i < N; ++i)
      psn[i + 1] = psn[i] + nums[i], psc[i + 1] = psc[i] + cost[i];

    vector<ll> dp(N + 1, LLONG_MAX);

    dp[0] = 0;
    for (int end = 1; end <= N; ++end) {
      for (int start = 0; start < end; ++start) {
        dp[end] =
            min(dp[end], dp[start] + 1LL * psn[end] * (psc[end] - psc[start]) +
                             1LL * k * (psc[N] - psc[start]));
      }
    }

    return dp[N];
  }
};
