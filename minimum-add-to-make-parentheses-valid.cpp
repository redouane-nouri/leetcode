/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minAddToMakeValid(string s) {
    int open = 0, closedWithNoOpen = 0;

    for (const char &c : s) {
      switch (c) {
      case '(':
        ++open;
        break;

      default:
        open ? --open : ++closedWithNoOpen;
      }
    }

    return closedWithNoOpen + open;
  }
};
