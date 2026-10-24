/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  long long maxAlternatingSum(vector<int> &nums) {
    const int N = nums.size();

    for (int &x : nums)
      x *= x;

    sort(nums.begin(), nums.end());

    return accumulate(nums.begin() + (N >> 1), nums.end(), 0LL) -
           accumulate(nums.begin(), nums.begin() + (N >> 1), 0LL);
  }
};
