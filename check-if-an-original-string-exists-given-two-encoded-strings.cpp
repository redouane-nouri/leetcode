/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool possiblyEquals(string s1, string s2) {
    const int N = s1.size(), M = s2.size();
    bool seen[41][41][1999]{};

    const auto dfs = [&](this auto &&self, int i, int j, int d) -> bool {
      if (i == N && j == M)
        return d == 0;

      bool &sn = seen[i][j][d + 999];
      if (sn)
        return false;

      sn = true;

      if (d == 0 && i < N && j < M && isalpha(s1[i]) && isalpha(s2[j]) &&
          s1[i] == s2[j] && self(i + 1, j + 1, d))
        return true;

      if (d <= 0 && i < N && isdigit(s1[i])) {
        int x = 0, k = i;

        while (k < N && isdigit(s1[k])) {
          x = x * 10 + s1[k++] - '0';

          if (self(k, j, d + x))
            return true;
        }
      }

      if (d >= 0 && j < M && isdigit(s2[j])) {
        int x = 0, k = j;

        while (k < M && isdigit(s2[k])) {
          x = x * 10 + s2[k++] - '0';

          if (self(i, k, d - x))
            return true;
        }
      }

      if (d > 0 && j < M && isalpha(s2[j]))
        if (self(i, j + 1, d - 1))
          return true;

      if (d < 0 && i < N && isalpha(s1[i]))
        if (self(i + 1, j, d + 1))
          return true;

      return false;
    };

    return dfs(0, 0, 0);
  }
};
