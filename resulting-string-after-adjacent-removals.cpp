/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string resultingString(string s) {
    string ans;

    for (const char &c : s) {
      if (!ans.empty()) {
        if (const int D = abs(ans.back() - c); D == 1 || D == 25) {
          ans.pop_back();
          continue;
        }
      }

      ans.push_back(c);
    }

    return ans;
  }
};
