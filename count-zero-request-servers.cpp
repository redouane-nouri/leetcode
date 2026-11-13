/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> countServers(int n, vector<vector<int>> &logs, int x,
                           vector<int> &queries) {
    sort(logs.begin(), logs.end(),
         [](const auto &a, const auto &b) -> bool { return a[1] < b[1]; });
    vector<int> ids(queries.size());
    iota(ids.begin(), ids.end(), 0);

    sort(ids.begin(), ids.end(),
         [&queries](const int &i, const int &j) -> bool {
           return queries[i] < queries[j];
         });

    vector<int> ans(queries.size()), cnt(n + 1, 0);
    int l = 0, r = 0, active = 0;
    const int N = logs.size();

    for (const int i : ids) {
      const int &q = queries[i];

      while (r < N && logs[r][1] <= q)
        if (cnt[logs[r++][0]]++ == 0)
          ++active;

      while (l < r && logs[l][1] < q - x)
        if (--cnt[logs[l++][0]] == 0)
          --active;

      ans[i] = n - active;
    }

    return ans;
  }
};
