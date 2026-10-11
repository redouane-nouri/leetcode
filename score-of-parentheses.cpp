/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int scoreOfParentheses(string s) {
    const int N = s.size();
    int ans = 0, depth = 0;

    for (int i = 0; i < N; ++i) {
      if (s[i] == '(') {
        ++depth;
        continue;
      }

      --depth;
      if (s[i - 1] == '(')
        ans += 1 << depth;
    }

    return ans;
  }
};
