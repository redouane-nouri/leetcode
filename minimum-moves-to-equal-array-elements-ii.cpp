/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minMoves2(vector<int> &nums) {
    nth_element(nums.begin(), nums.begin() + (nums.size() >> 1), nums.end());

    const int median = nums[nums.size() >> 1];

    int ans = 0;

    for (const int &x : nums)
      ans += abs(x - median);

    return ans;
  }
};
