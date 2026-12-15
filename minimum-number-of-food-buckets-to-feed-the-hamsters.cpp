/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minimumBuckets(string hamsters) {
    const int N = hamsters.size();

    int ans = 0;
    for (int i = 0; i < N; ++i) {
      if (hamsters[i] == 'H') {
        if (i + 1 < N && hamsters[i + 1] == '.')
          ++ans, i += 2;
        else if (i > 0 && hamsters[i - 1] == '.')
          ++ans;
        else
          return -1;
      }
    }

    return ans;
  }
};
