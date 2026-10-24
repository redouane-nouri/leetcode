/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string largestNumber(vector<int> &nums) {
    vector<string> strs;
    strs.reserve(nums.size());

    for (const int &x : nums)
      strs.push_back(to_string(x));

    sort(strs.begin(), strs.end(),
         [](const auto &a, const auto &b) -> bool { return a + b > b + a; });

    if (strs[0] == "0")
      return "0";

    string ans;

    for (const auto &str : strs)
      ans += str;

    return ans;
  }
};
