/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minimumSumSubarray(vector<int> &nums, int l, int r) {
    const int N = nums.size();
    int ans = INT_MAX;

    for (int len = l; len <= r; ++len) {
      int sum = 0;

      for (int i = 0; i < N; ++i) {
        sum += nums[i];

        if (i >= len)
          sum -= nums[i - len];

        if (sum > 0 && i >= len - 1 && sum < ans)
          ans = sum;
      }
    }

    return ans == INT_MAX ? -1 : ans;
  }
};
