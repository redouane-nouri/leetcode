/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minOperations(string s) {
    const int N = s.size();
    char mn = s[0], mx = s[0];
    bool isSorted = true;

    for (int i = 1; i < N; ++i) {
      mn = min(mn, s[i]), mx = max(mx, s[i]);

      if (isSorted && s[i] < s[i - 1])
        isSorted = false;
    }

    if (isSorted)
      return 0;

    if (N == 2)
      return -1;

    if (s[0] == mn || s[N - 1] == mx)
      return 1;

    for (int i = 1; i < N - 1; ++i)
      if (s[i] == mn || s[i] == mx)
        return 2;

    return 3;
  }
};
