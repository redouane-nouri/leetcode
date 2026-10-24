/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int sumCounts(vector<int> &nums) {
    const int N = nums.size();
    int ans = 0;

    for (int i = 0; i < N; ++i) {
      unordered_set<int> s;

      for (int j = i; j < N; ++j) {
        s.insert(nums[j]);
        ans += s.size() * s.size();
      }
    }

    return ans;
  }
};
