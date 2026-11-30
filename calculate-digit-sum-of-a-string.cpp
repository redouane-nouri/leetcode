/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string digitSum(string s, int k) {
    while (s.length() > k) {
      string curr;
      const int N = s.length();

      for (int i = 0; i < N; i += k) {
        int sum = 0;

        for (int j = i; j < min(i + k, N); ++j)
          sum += s[j] - '0';

        curr += to_string(sum);
      }

      s = move(curr);
    }

    return s;
  }
};
