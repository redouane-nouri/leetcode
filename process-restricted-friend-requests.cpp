/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

struct DSU {
  vector<int> parent, size;

  DSU(const int &N) : parent(N), size(N, 1) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(const int &U) {
    if (parent[U] == U)
      return U;

    return parent[U] = find(parent[U]);
  }

  void unite(int u, int v) {
    u = find(u), v = find(v);

    if (u != v) {
      if (size[u] < size[v])
        swap(u, v);

      parent[v] = u;
      size[u] += size[v];
    }
  }
};

class Solution {
public:
  vector<bool> friendRequests(int n, vector<vector<int>> &restrictions,
                              vector<vector<int>> &requests) {
    DSU dsu(n);
    vector<unordered_set<int>> rests(n);

    for (const auto &rest : restrictions)
      rests[rest[0]].insert(rest[1]), rests[rest[1]].insert(rest[0]);

    vector<bool> ans;
    ans.reserve(n);

    for (const auto &req : requests) {
      int u = dsu.find(req[0]), v = dsu.find(req[1]);

      if (u == v) {
        ans.push_back(true);
        continue;
      }

      if (rests[u].count(v)) {
        ans.push_back(false);
        continue;
      }

      if (dsu.size[u] < dsu.size[v])
        swap(u, v);

      for (const int &x : rests[v]) {
        rests[x].erase(v);
        rests[x].insert(u);
        rests[u].insert(x);
      }

      rests[v].clear();

      dsu.unite(u, v);
      ans.push_back(true);
    }

    return ans;
  }
};
