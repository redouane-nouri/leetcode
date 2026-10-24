/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  vector<int> targetIndices(vector<int> &nums, int target) {
    int less = 0, equal = 0;

    for (int &x : nums)
      less += x < target, equal += x == target;

    nums.resize(equal);
    iota(nums.begin(), nums.end(), less);

    return nums;
  }
};
