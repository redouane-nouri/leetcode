/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
  static constexpr int MOD = 1e9 + 7;

public:
  int numOfSubarrays(vector<int> &arr) {
    const int N = arr.size();
    vector<int> pre(N + 1);
    pre[0] = 0;

    for (int i = 0; i < N; ++i)
      pre[i + 1] = pre[i] + arr[i];

    int o = 0, e = 1;
    ll ans = 0;

    for (int i = 1; i <= N; ++i)
      pre[i] % 2 ? (ans += e, ++o) : (ans += o, ++e);

    return ans % MOD;
  }
};
