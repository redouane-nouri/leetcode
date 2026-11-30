/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool checkString(string s) {
    bool bSeen = false;

    for (const char &c : s)
      switch (c) {
      case 'b':
        bSeen = true;
        break;

      default:
        if (bSeen)
          return false;
      }

    return true;
  }
};
