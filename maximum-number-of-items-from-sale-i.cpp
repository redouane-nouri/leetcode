/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int maximumSaleItems(vector<vector<int>> &items, int budget) {
    vector<int> dp(budget + 1, 0);
    int minPrice = INT_MAX;

    for (const auto &item : items) {
      const int &factor = item[0], price = item[1];
      minPrice = min(minPrice, price);

      int count = 0;
      for (const auto &other : items)
        if (other[0] % factor == 0)
          ++count;

      for (int j = budget; j >= price; --j)
        dp[j] = max(dp[j], dp[j - price] + count);
    }

    int ans = 0;
    for (int j = 0; j <= budget; ++j)
      ans = max(ans, dp[j] + (budget - j) / minPrice);

    return ans;
  }
};
