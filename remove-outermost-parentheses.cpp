/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string removeOuterParentheses(string s) {
    int depth = 0;
    string ans;

    for (const char &c : s)
      switch (c) {
      case '(':
        if (depth++)
          ans += c;
        break;

      default:
        if (--depth)
          ans += c;
      }

    return ans;
  }
};
