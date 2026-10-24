/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
  vector<vector<ll>> pascalsTable;
  static constexpr ll MOD = 1e9 + 7;

  ll dfs(const vector<int> &nums) {
    const int N = nums.size();

    if (N <= 2)
      return 1;

    vector<int> l, r;
    for (int i = 1; i < N; ++i)
      if (nums[i] < nums[0])
        l.push_back(nums[i]);
      else
        r.push_back(nums[i]);

    ll lw = dfs(l), rw = dfs(r);

    return lw * rw % MOD * pascalsTable[N - 1][l.size()] % MOD;
  };

public:
  int numOfWays(vector<int> &nums) {
    const int N = nums.size();

    pascalsTable.resize(N + 1);
    pascalsTable[0] = vector<ll>(1, 1);

    for (int i = 1; i < N + 1; ++i) {
      pascalsTable[i] = vector<ll>(i + 1);
      pascalsTable[i][0] = pascalsTable[i][i] = 1;

      for (int j = 1; j < i; ++j)
        pascalsTable[i][j] =
            (pascalsTable[i - 1][j] + pascalsTable[i - 1][j - 1]) % MOD;
    }

    return (dfs(nums) - 1 + MOD) % MOD;
  }
};
