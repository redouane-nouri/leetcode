/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minChanges(string s) {
    const int N = s.size();
    int ans = 0;

    for (int i = 0; i < N; i += 2)
      if (s[i] != s[i + 1])
        ++ans;

    return ans;
  }
};
