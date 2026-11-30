/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int maxLength(vector<int> &nums) {
    int ans = 2, p = 1, l = 0, r = 0;
    const int N = nums.size();

    while (r < N) {
      while (gcd(p, nums[r]) > 1)
        p /= nums[l], ++l;

      ans = max(ans, r - l + 1);
      p *= nums[r];
      ++r;
    }

    return ans;
  }
};
