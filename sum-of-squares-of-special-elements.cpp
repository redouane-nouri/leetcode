/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int sumOfSquares(vector<int> &nums) {
    const int N = nums.size();

    int ans = 0;
    for (int i = 1; i * i <= N; ++i) {
      if (N % i)
        continue;

      ans += nums[i - 1] * nums[i - 1];
      int j = N / i;

      if (j != i)
        ans += nums[j - 1] * nums[j - 1];
    }

    return ans;
  }
};
