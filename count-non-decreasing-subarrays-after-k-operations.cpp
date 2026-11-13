/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  ll countNonDecreasingSubarrays(vector<int> &nums, int k) {
    const int N = nums.size();
    deque<pair<int, int>> dq;
    ll change = 0, ans = 0;

    for (int r = N - 1, l = N - 1; l >= 0; --l) {
      const int &x = nums[l];
      int cnt = 1;

      while (!dq.empty() && x >= dq.front().first) {
        const auto &[v, c] = dq.front();
        cnt += c, change += 1LL * (x - v) * c, dq.pop_front();
      }

      dq.emplace_front(x, cnt);

      while (change > k) {
        auto &[v, c] = dq.back();

        change -= v - nums[r--];

        if (--c == 0)
          dq.pop_back();
      }

      ans += r - l + 1;
    }

    return ans;
  }
};
