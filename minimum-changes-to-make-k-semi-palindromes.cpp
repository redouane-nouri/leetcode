/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minimumChanges(string s, int k) {
    const int N = s.size();

    vector<vector<int>> facs(N + 1);

    for (int d = 1; d <= N >> 1; ++d)
      for (int m = d * 2; m <= N; m += d)
        facs[m].push_back(d);

    const auto calcChngs = [&facs, &s](const int &strt, const int &len) {
      int ans = len;

      for (const int &div : facs[len]) {
        int chrs = len / div, chng = 0;

        for (int offs = 0; offs < div; ++offs)
          for (int i = 0; i < chrs >> 1; ++i)
            if (s[strt + offs + i * div] !=
                s[strt + offs + (chrs - i - 1) * div])
              ++chng;

        ans = min(ans, chng);
      }

      return ans;
    };

    vector chngs(N, vector<int>(N));
    for (int i = 0; i + 1 < N; ++i)
      for (int j = i + 1; j < N; ++j)
        chngs[i][j] = calcChngs(i, j - i + 1);

    vector<int> prev(N);
    for (int strt = 0; strt < N; ++strt)
      prev[strt] = chngs[strt][N - 1];

    for (int seg = 2; seg <= k; ++seg) {
      vector<int> curr(N, N);
      int lim = N - 1 - (seg - 1 << 1);

      for (int strt = 0; strt + (seg << 1) <= N; ++strt)
        for (int end = strt + 1; end <= lim; ++end)
          curr[strt] = min(curr[strt], chngs[strt][end] + prev[end + 1]);

      swap(prev, curr);
    }

    return prev[0];
  }
};
