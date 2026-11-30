/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int maxSelectedElements(vector<int> &nums) {
    sort(nums.begin(), nums.end());

    const int N = nums.size();
    vector<int> dp(nums[N - 1] + 2, 0);

    int ans = 0;
    for (const int &x : nums) {
      dp[x + 1] = max(dp[x + 1], dp[x] + 1);
      dp[x] = max(dp[x], dp[x - 1] + 1);
      ans = max({ans, dp[x], dp[x + 1]});
    }

    return ans;
  }
};
