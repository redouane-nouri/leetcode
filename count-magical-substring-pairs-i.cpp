/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int countMagicalPairs(string s) {
    const auto count = [&s](int from, int to, int step,
                            map<int, int> &cnt) -> void {
      set<char> seen;

      for (int i = from; i != to + step; i += step) {
        seen.insert(s[i]);
        ++cnt[seen.size()];
      }
    };

    int ans = 0;

    for (int j = 0; j < s.size() - 1; ++j) {
      map<int, int> cntL, cntR;

      count(j, 0, -1, cntL);
      count(j + 1, s.size() - 1, 1, cntR);

      for (auto &[d, left] : cntL) {
        auto it = cntR.find(d);

        if (it != cntR.end())
          ans += left * it->second;
      }
    }

    return ans;
  }
};
