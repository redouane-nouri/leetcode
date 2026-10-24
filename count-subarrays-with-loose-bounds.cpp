/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  long long countSubarrays(vector<int> &nums, int minK, int maxK) {
    long long ans = 0;
    int sz = 0;

    for (const int &x : nums) {
      if (x < minK || x > maxK)
        sz = 0;
      else
        ++sz;

      ans += sz;
    }

    return ans;
  }
};
