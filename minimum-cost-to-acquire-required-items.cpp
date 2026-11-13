/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  long long minimumCost(int cost1, int cost2, int costBoth, int need1,
                        int need2) {
    if (cost1 + cost2 <= costBoth)
      return 1LL * cost1 * need1 + 1LL * cost2 * need2;

    if (need1 < need2)
      swap(need1, need2), swap(cost1, cost2);

    return 1LL * need2 * costBoth +
           1LL * (need1 - need2) * min(cost1, costBoth);
  }
};
