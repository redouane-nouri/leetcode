/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  vector<int> solve(vector<int> &nums, bool isOdd) {
    int mx = INT_MIN, mn = INT_MAX, ops = 0;

    for (const int &v : nums)
      if (isOdd = !isOdd; isOdd && (v & 1) || !isOdd && !(v & 1))
        mx = max(mx, v), mn = min(mn, v);
      else
        ++ops, mx = max(mx, v - 1), mn = min(mn, v + 1);

    return {ops, mx - mn};
  }

public:
  vector<int> makeParityAlternating(vector<int> &nums) {
    const int N = nums.size();

    if (N == 1)
      return {0, 0};

    unordered_set<int> s(nums.begin(), nums.end());

    if (s.size() == 1)
      return {N >> 1, 1};

    auto firstOdd = solve(nums, false), firstEven = solve(nums, true);

    if (firstOdd[0] == firstEven[0])
      return firstOdd[1] < firstEven[1] ? firstOdd : firstEven;

    return firstOdd[0] < firstEven[0] ? firstOdd : firstEven;
  }
};
