/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  int nthUglyNumber(int n, ll a, ll b, ll c) {
    const ll lcmab = lcm(a, b), lcmac = lcm(a, c), lcmbc = lcm(b, c),
             lcmabc = lcm(lcmab, c);

    const auto count = [&](const ll x) -> ll {
      return x / a + x / b + x / c - x / lcmab - x / lcmac - x / lcmbc +
             x / lcmabc;
    };

    ll lo = 1, hi = 2e9;

    while (lo < hi) {
      ll mid = lo + (hi - lo >> 1);

      (count(mid) >= n) ? (hi = mid) : (lo = mid + 1);
    }

    return lo;
  }
};
