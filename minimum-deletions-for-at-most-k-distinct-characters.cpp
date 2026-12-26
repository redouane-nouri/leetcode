/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minDeletion(string s, int k) {
    int cnt[26]{};

    for (char c : s)
      ++cnt[c - 'a'];

    sort(cnt, cnt + 26);
    return accumulate(cnt, cnt + 26 - k, 0);
  }
};
