/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minOperations(vector<int> &nums) {
    int i0;
    bool inc = true, dec = true;

    const int N = nums.size();

    for (int i = 0; i < N; ++i) {
      if (nums[i] == 0)
        i0 = i;

      const int &next = i == N - 1 ? nums[0] : nums[i + 1];

      if (next != (nums[i] + 1) % N)
        inc = false;

      if (next != (nums[i] - 1 + N) % N)
        dec = false;
    }

    if (inc)
      return min(i0, N - i0 + 2);

    if (dec)
      return min(i0 + 2, N - i0);

    return -1;
  }
};
