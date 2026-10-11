/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool checkValidString(string s) {
    int op = 0, cl = 0;

    for (const char &c : s) {
      switch (c) {
      case '(':
        ++op, ++cl;
        break;

      case ')':
        --op, --cl;
        break;

      default:
        --op, ++cl;
      }

      if (cl < 0)
        return false;

      op = max(op, 0);
    }

    return op == 0;
  }
};
