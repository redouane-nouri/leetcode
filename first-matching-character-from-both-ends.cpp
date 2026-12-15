/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int firstMatchingIndex(string s) {
    const int N = s.size();
    for (int i = 0; i < (N + 1) >> 1; ++i)
      if (s[i] == s[N - i - 1])
        return i;

    return -1;
  }
};
