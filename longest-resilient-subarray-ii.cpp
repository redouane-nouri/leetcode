/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int resilientSubarray(vector<int> &nums, int k) {
    const int N = nums.size();
    int i = 0, ans = 1;

    while (i < N) {
      int r = nums[i] % k, j = i + 1;

      while (j < N && nums[j] % k == r)
        ++j;

      int len = j - i, cycles = k / gcd(k, r);
      ans = max(ans, len - (len - 1) % cycles);

      i = j;
    }

    return ans;
  }
};
