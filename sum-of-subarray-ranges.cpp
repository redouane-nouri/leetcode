/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  long long subArrayRanges(vector<int> &nums) {
    ll ans = 0;
    const int N = nums.size();

    const auto calc = [&](const int sign) {
      stack<int> s;

      for (int r = 0; r <= N; ++r) {
        while (!s.empty() &&
               (r == N || sign * nums[s.top()] <= sign * nums[r])) {
          int m = s.top();
          s.pop();
          int l = s.empty() ? -1 : s.top();
          ans += 1LL * sign * nums[m] * (m - l) * (r - m);
        }

        s.push(r);
      }
    };

    calc(1);
    calc(-1);

    return ans;
  }
};
