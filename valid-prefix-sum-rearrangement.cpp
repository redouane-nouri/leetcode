/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> rearrangeArray(vector<int> &nums, long long k) {
    const int N = nums.size();
    sort(nums.begin(), nums.end());

    long long sum = 0;
    for (int i = 0; i < N; ++i) {
      sum += nums[i];

      if (sum < k)
        continue;

      if (sum > k)
        break;

      if (i == N - 1)
        return {};

      if (nums[i] == nums[N - 1]) {
        int j = lower_bound(nums.begin(), nums.end(), nums[i]) - nums.begin();

        if (j == 0)
          return {};

        swap(nums[j - 1], nums[i + 1]);
      } else {
        swap(nums[i], nums[N - 1]);
      }
    }

    return nums;
  }
};
