/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int longestMonotonicSubarray(vector<int> &nums) {
    int inc = 1, dec = 1, ans = 1;
    const int N = nums.size();

    for (int i = 0; i < N - 1; ++i) {
      if (nums[i + 1] > nums[i])
        ++inc, dec = 1;
      else if (nums[i + 1] < nums[i])
        ++dec, inc = 1;
      else
        inc = 1, dec = 1;

      ans = max({ans, inc, dec});
    }

    return ans;
  }
};
