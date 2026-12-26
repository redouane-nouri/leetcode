/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int longestSubarray(vector<int> &nums) {
    const int N = nums.size();
    int l = 0, r, ans = 1, prev = 0;

    while (l < N) {
      r = l + 1;

      while (r < N && nums[r - 1] <= nums[r])
        ++r;

      int len = r - l;

      ans = max(ans, min(N, len + 1));

      if (l > 0 && (prev == 1 || len == 1 || nums[l - 2] <= nums[l] ||
                    nums[l - 1] <= nums[l + 1]))
        ans = max(ans, prev + len);

      prev = len;
      l = r;
    }

    return ans;
  }
};
