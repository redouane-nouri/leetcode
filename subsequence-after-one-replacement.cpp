/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool canMakeSubsequence(string s, string t) {
    const int N = s.size();

    int usedIdx = 0, notUsedIdx = 0;

    for (const char &c : t) {
      usedIdx = max(notUsedIdx + 1,
                    (usedIdx < N && s[usedIdx] == c ? usedIdx + 1 : usedIdx));

      if (notUsedIdx < N && s[notUsedIdx] == c)
        ++notUsedIdx;

      if (usedIdx == N)
        return true;
    }

    return false;
  }
};
