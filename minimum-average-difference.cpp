/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minimumAverageDifference(vector<int> &nums) {
    const int N = nums.size();
    long long l = 0, r = accumulate(nums.begin(), nums.end(), 0LL),
              mn = LLONG_MAX;
    int ans = 0;

    for (int i = 0; i < N; ++i) {
      l += nums[i], r -= nums[i];

      const long long LAVG = l / (i + 1),
                      RAVG = (i == N - 1) ? 0 : (r / (N - i - 1)),
                      DIFF = abs(LAVG - RAVG);

      if (DIFF < mn)
        mn = DIFF, ans = i;
    }

    return ans;
  }
};
