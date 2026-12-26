/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> toggleLightBulbs(vector<int> &bulbs) {
    bitset<101> on;

    for (const int b : bulbs)
      ++cnt[b];

    vector<int> ans;
    for (int i = 1; i <= 100; ++i)
      if (cnt[i] && cnt[i] & 1)
        ans.push_back(i);

    return ans;
  }
};
