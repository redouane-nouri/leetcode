/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minimizeSum(vector<int> &nums) {
    sort(nums.begin(), nums.end());

    const int N = nums.size();

    return min(
        {nums[N - 1] - nums[2], nums[N - 2] - nums[1], nums[N - 3] - nums[0]});
  }
};
