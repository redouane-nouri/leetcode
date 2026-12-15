/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int rob(vector<int> &nums) {
    int prevBest1 = 0, best1 = 0, prevBest2 = 0, best2 = 0;
    const int N = nums.size();

    if (N == 1)
      return nums[0];

    for (int i = 0; i < N; ++i) {
      if (i < N - 1) {
        int newBest1 = max(best1, prevBest1 + nums[i]);
        prevBest1 = best1;
        best1 = newBest1;
      }

      if (i > 0) {
        int newBest2 = max(best2, prevBest2 + nums[i]);
        prevBest2 = best2;
        best2 = newBest2;
      }
    }

    return max(best1, best2);
  }
};
