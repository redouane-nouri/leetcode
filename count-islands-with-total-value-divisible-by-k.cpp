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
  int countIslands(vector<vector<int>> &grid, int k) {
    const int M = grid.size(), N = grid[0].size();
    DSU dsu(M * N);

    int idx = -1;
    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        ++idx;

        if (!grid[i][j])
          continue;

        if (i < M - 1 && grid[i + 1][j] != 0)
          dsu.unite(idx, idx + N);

        if (j < N - 1 && grid[i][j + 1] != 0)
          dsu.unite(idx, idx + 1);
      }
    }

    idx = -1;
    unordered_map<int, long long> parentToSum;
    for (int i = 0; i < M; ++i) {
      for (int j = 0; j < N; ++j) {
        ++idx;

        if (grid[i][j])
          parentToSum[dsu.find(idx)] += grid[i][j];
      }
    }

    int ans = 0;

    for (const auto &[_, v] : parentToSum)
      if (v % k == 0)
        ++ans;

    return ans;
  }
};
