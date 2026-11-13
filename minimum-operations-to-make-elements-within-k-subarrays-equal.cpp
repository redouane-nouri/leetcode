/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  long long minOperations(vector<int> &nums, int x, int k) {
    const int N = nums.size();
    vector<ll> costs(N, LLONG_MAX);

    multiset<int> l, r;
    ll sumL = 0, sumR = 0;

    for (int i = 0; i < N; ++i) {
      const int &v = nums[i];

      (l.empty() || v <= *l.rbegin()) ? (l.insert(v), sumL += v)
                                      : (r.insert(v), sumR += v);

      if (i >= x) {
        auto it = l.find(nums[i - x]);

        if (it != l.end()) {
          sumL -= *it, l.erase(it);
        } else {
          it = r.find(nums[i - x]);
          sumR -= *it;
          r.erase(it);
        }
      }

      if (l.size() > r.size() + 1) {
        const auto &it = prev(l.end());
        sumL -= *it, sumR += *it, r.insert(*it), l.erase(it);
      } else if (r.size() > l.size()) {
        const auto it = r.begin();
        sumR -= *it, sumL += *it, l.insert(*it), r.erase(it);
      }

      if (i >= x - 1)
        costs[i] = ((ll)*l.rbegin() * l.size() - sumL) +
                   (sumR - (ll)*l.rbegin() * r.size());
    }

    vector<ll> prev(N + 1, 0), curr(N + 1);

    for (int len = 1; len <= k; ++len) {
      fill(curr.begin(), curr.end(), LLONG_MAX);

      for (int i = len * x; i <= N; ++i)
        curr[i] = min(curr[i - 1], costs[i - 1] + prev[i - x]);

      swap(prev, curr);
    }

    return prev[N];
  }
};
