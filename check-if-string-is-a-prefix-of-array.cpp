/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool isPrefixString(string s, vector<string> &words) {
    const int N = s.size(), M = words.size();

    int i = 0;
    for (const auto &w : words) {
      for (const char c : w)
        if (i >= N || c != s[i++])
          return false;

      if (i == N)
        return true;
    }

    return false;
  }
};
