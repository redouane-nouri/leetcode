/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<vector<int>> validArrangement(vector<vector<int>> &pairs) {
    unordered_map<int, vector<int>> adj;
    unordered_map<int, int> deg;

    for (const auto &p : pairs)
      adj[p[0]].push_back(p[1]), ++deg[p[0]], --deg[p[1]];

    int sta = pairs[0][0];
    for (const auto &[u, d] : deg) {
      if (d == 1) {
        sta = u;
        break;
      }
    }

    vector<int> path;

    const auto dfs = [&adj, &path](this auto &self, const int &U) -> void {
      while (!adj[U].empty()) {
        const int V = adj[U].back();
        adj[U].pop_back();
        self(V);
      }

      path.push_back(U);
    };

    dfs(sta);

    reverse(path.begin(), path.end());

    vector<vector<int>> ans;
    for (int i = 1; i < path.size(); ++i)
      ans.push_back({path[i - 1], path[i]});

    return ans;
  }
};
