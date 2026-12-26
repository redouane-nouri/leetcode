/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  long long appealSum(string s) {
    int last[26];
    long long ans = 0;
    const int N = s.size();

    fill(last, last + 26, -1);

    for (int i = 0; i < N; ++i) {
      int idx = s[i] - 'a';
      ans += 1LL * (i - last[idx]) * (N - i);
      last[idx] = i;
    }

    return ans;
  }
};
