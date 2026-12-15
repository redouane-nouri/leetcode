/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> arrayChange(vector<int> &nums, vector<vector<int>> &operations) {
    unordered_map<int, int> final;

    for (const auto &o : views::reverse(operations))
      final[o[0]] = final.count(o[1]) ? final[o[1]] : o[1];

    for (int &x : nums)
      if (final.count(x))
        x = final[x];

    return nums;
  }
};
