/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minMoves(vector<int> &nums) {
    const int mx = *max_element(nums.begin(), nums.end());

    int ans = 0;

    for (const int &x : nums)
      ans += mx - x;

    return ans;
  }
};
