/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  vector<int> maxProductPair(vector<int> &nums, int target) {
    map<int, int> mp;
    const int N = nums.size();

    for (int i = 0; i < N; ++i)
      mp[nums[i]] = i;

    vector<int> ans = {-1, -1};
    auto l = mp.begin(), r = prev(mp.end());

    while (l->first < r->first) {
      int sum = l->first + r->first;

      if (sum == target) {
        ans = {r->second, l->second};
        ++l, --r;
      } else if (sum < target) {
        ++l;
      } else {
        --r;
      }
    }

    return ans;
  }
};
