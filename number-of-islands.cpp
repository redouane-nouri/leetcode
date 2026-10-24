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
  int numIslands(vector<vector<char>> &grid) {
    const int M = grid.size(), N = grid[0].size();
    DSU dsu(M * N);

    const auto id = [&N](const int &i, const int &j) -> int {
      return i * N + j;
    };

    int ans = 0;
    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        if (grid[i][j] == '0')
          continue;

        ++ans;

        const int U = id(i, j);

        if (i && grid[i - 1][j] == '1') {
          const int V = id(i - 1, j);

          if (dsu.find(U) != dsu.find(V))
            dsu.unite(U, V), --ans;
        }

        if (j && grid[i][j - 1] == '1') {
          const int V = id(i, j - 1);

          if (dsu.find(U) != dsu.find(V))
            dsu.unite(U, V), --ans;
        }
      }
    }

    return ans;
  }
};
