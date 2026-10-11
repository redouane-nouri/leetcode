/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minInsertions(string s) {
    int need = 0, ans = 0;

    for (const char &c : s) {
      switch (c) {
      case '(':
        need += 2;

        if (need & 1)
          ++ans, --need;
        break;

      default:
        if (!need)
          ++ans, need = 1;
        else
          --need;
      }
    }

    return ans + need;
  }
};
