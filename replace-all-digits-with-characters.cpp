/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string replaceDigits(string s) {
    const int N = s.size();

    for (int i = 1; i < N; i += 2)
      s[i] = s[i - 1] + s[i] - '0';

    return s;
  }
};
