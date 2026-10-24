/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  void rotate(vector<int> &nums, int k) {
    const int N = nums.size();
    k %= N;

    if (!k)
      return;

    int moved = 0;

    for (int start = 0; moved < N; ++start) {
      int i = start, prev = nums[i];

      do {
        i = (i + k) % N;
        swap(prev, nums[i]);
        ++moved;
      } while (i != start);
    }
  }
};
