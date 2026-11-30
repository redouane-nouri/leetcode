/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> findSubtreeSizes(vector<int> &parent, string s) {
    const int N = parent.size();
    vector<vector<int>> adj(N);

    for (int i = 1; i < N; ++i)
      adj[parent[i]].push_back(i);

    array<int, 26> last;
    last.fill(-1);

    vector<int> nparent(parent);

    const auto dfs = [&](this auto &&self, int i) -> void {
      int idx = s[i] - 'a', prev = last[idx];

      if (prev != -1)
        nparent[i] = prev;

      last[idx] = i;

      for (const int &child : adj[i])
        self(child);

      last[idx] = prev;
    };

    dfs(0);

    vector<vector<int>> nadj(N);
    for (int i = 1; i < N; ++i)
      nadj[nparent[i]].push_back(i);

    vector<int> res(N, 1);

    const auto ndfs = [&](this auto &&self, int i) -> int {
      for (const int &child : nadj[i])
        res[i] += self(child);

      return res[i];
    };

    ndfs(0);

    return res;
  }
};
