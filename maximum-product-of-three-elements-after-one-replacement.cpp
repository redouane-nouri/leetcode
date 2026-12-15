/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  long long maxProduct(vector<int> &nums) {
    int mx1 = 0, mx2 = 0;

    for (int &x : nums) {
      x = abs(x);
      mx2 = max(mx2, min(mx1, x));
      mx1 = max(mx1, x);
    }

    return 100'000LL * mx1 * mx2;
  }
};
