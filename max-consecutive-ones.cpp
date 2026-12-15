/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int findMaxConsecutiveOnes(vector<int> &nums) {
    int ans = 0, curr = 0;

    if (nums.back() == 1)
      nums.push_back(0);

    for (const int &x : nums)
      x == 1 ? (++curr) : (ans = max(ans, curr), curr = 0);

    return ans;
  }
};
