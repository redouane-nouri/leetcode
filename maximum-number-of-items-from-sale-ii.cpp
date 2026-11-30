/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int maximumSaleItems(vector<vector<int>> &items, int budget) {
    sort(items.begin(), items.end(),
         [](const auto &a, const auto &b) -> bool { return a[1] < b[1]; });

    const int MX = (*max_element(
        items.begin(), items.end(),
        [](const auto &a, const auto &b) -> bool { return a[0] < b[0]; }))[0];

    vector<int> facs(MX + 1, 0);
    for (const auto &x : items)
      ++facs[x[0]];

    for (int i = 1; i <= MX; ++i)
      if (facs[i])
        for (int j = i << 1; j <= MX; j += i)
          facs[i] += facs[j];

    const int MN = items[0][1];
    int ans = 0;

    for (const auto &x : items) {
      const int &f = x[0], &p = x[1];

      if (p - MN > MN)
        break;

      const int bonus = min(facs[f] - 1, budget / p);
      ans += bonus << 1;
      budget -= bonus * p;
    }

    ans += budget / MN;

    return ans;
  }
};
