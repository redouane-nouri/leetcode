/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minSubArrayLen(int target, vector<int> &nums) {
    int l = 0, ans = INT_MAX, sum = 0;
    const int N = nums.size();

    for (int r = 0; r < N; ++r) {
      sum += nums[r];

      while (sum >= target) {
        ans = min(ans, r - l + 1);
        sum -= nums[l];
        ++l;
      }
    }

    return ans == INT_MAX ? 0 : ans;
  }
};
