/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {

public:
  int calculate(string s) {
    const int N = s.size();
    int res = 0, prev = 0, curr = 0;
    char op = '+';

    for (int i = 0; i < N; ++i) {
      const char c = s[i];

      if (isdigit(c))
        curr = curr * 10 + (c - '0');

      if ((!isdigit(c) && !isspace(c)) || i == N - 1) {
        switch (op) {
        case '+':
          res += prev;
          prev = curr;
          break;

        case '-':
          res += prev;
          prev = -curr;
          break;

        case '*':
          prev = prev * curr;
          break;

        case '/':
          prev = prev / curr;
          break;
        }

        op = c;
        curr = 0;
      }
    }

    return res += prev;
  }
};
