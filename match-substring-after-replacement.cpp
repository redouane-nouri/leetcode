/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool matchReplacement(string s, string sub, vector<vector<char>> &mappings) {
    const int N = s.size(), M = sub.size();
    unordered_map<char, unordered_set<char>> mp;

    for (const auto &m : mappings)
      mp[m[0]].insert(m[1]);

    for (int i = 0; i + M <= N; ++i) {
      for (int j = 0; j < M; ++j) {
        if (s[i + j] != sub[j] && !mp[sub[j]].count(s[i + j]))
          break;

        if (j + 1 == M)
          return true;
      }
    }

    return false;
  }
};
