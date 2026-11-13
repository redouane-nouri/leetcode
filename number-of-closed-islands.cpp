/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

struct DSU {
  vector<int> parent, size;

  DSU(const int N) : parent(N), size(N, 1) {
    iota(parent.begin(), parent.end(), 0);
  }

  int find(const int u) {
    if (parent[u] == u)
      return u;

    return parent[u] = find(parent[u]);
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
  int closedIsland(vector<vector<int>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    const int BORDER = M * N;
    DSU dsu(BORDER + 1);

    int idx = -1;
    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        ++idx;

        if (grid[i][j] != 0)
          continue;

        if (i == 0 || j == 0 || i == M - 1 || j == N - 1)
          dsu.unite(idx, BORDER);

        if (i < M - 1 && grid[i + 1][j] == 0)
          dsu.unite(idx, idx + N);

        if (j < N - 1 && grid[i][j + 1] == 0)
          dsu.unite(idx, idx + 1);
      }
    }

    unordered_set<int> parents;
    const int BORDER_PARENT = dsu.find(BORDER);

    idx = -1;
    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        ++idx;

        if (grid[i][j] != 0)
          continue;

        const int PARENT = dsu.find(idx);

        if (PARENT != BORDER_PARENT)
          parents.insert(PARENT);
      }
    }

    return parents.size();
  }
};
