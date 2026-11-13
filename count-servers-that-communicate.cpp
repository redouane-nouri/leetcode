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
  int countServers(vector<vector<int>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    DSU dsu(M + N);

    int tot = 0;
    for (int i = 0; i < M; ++i)
      for (int j = 0; j < N; ++j)
        if (grid[i][j])
          dsu.unite(i, M + j), ++tot;

    int lone = 0;
    for (int id = 0; id < M + N; ++id)
      if (dsu.find(id) == id && dsu.size[id] == 2)
        ++lone;

    return tot - lone;
  }
};
