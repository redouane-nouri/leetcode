/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> majorityElement(vector<int> &nums) {
    const int N = nums.size();
    int c1 = 0, c2 = 0, cnt1 = 0, cnt2 = 0;

    for (const int &x : nums) {
      if (x == c1)
        ++cnt1;
      else if (x == c2)
        ++cnt2;
      else if (cnt1 == 0)
        c1 = x, cnt1 = 1;
      else if (cnt2 == 0)
        c2 = x, cnt2 = 1;
      else
        --cnt1, --cnt2;
    }

    cnt1 = cnt2 = 0;

    for (const int &x : nums)
      if (x == c1)
        ++cnt1;
      else if (x == c2)
        ++cnt2;

    vector<int> ans;

    if (cnt1 > N / 3)
      ans.push_back(c1);

    if (cnt2 > N / 3)
      ans.push_back(c2);

    return ans;
  }
};
