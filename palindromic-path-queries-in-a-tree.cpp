/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class BIT {
  int n;
  vector<int> tree;

  int lowBit(const int &X) { return X & -X; }

public:
  BIT(const int &N) : n(N), tree(N + 1, 0) {};

  void update(int i, const int &X) {
    while (i <= n)
      tree[i] ^= X, i += lowBit(i);
  }

  int query(int i) {
    int res = 0;
    while (i)
      res ^= tree[i], i -= lowBit(i);

    return res;
  }

  void updateRange(const int &l, const int &r, const int &X) {
    update(l, X);
    update(r + 1, X);
  }
};

class Solution {
public:
  vector<bool> palindromePath(int n, vector<vector<int>> &edges, string s,
                              vector<string> &queries) {
    vector<vector<int>> g(n);
    for (const auto &e : edges)
      g[e[0]].push_back(e[1]), g[e[1]].push_back(e[0]);

    const int LOG_JUMPS = __lg(max(n - 1, 1)) + 1;
    vector up(n, vector<int>(LOG_JUMPS));
    vector<int> depth(n, 0), tin(n), tout(n);
    int t = 0;

    depth[0] = -1;

    const auto flatten = [&tin, &tout, &depth, &g, &t,
                          &up](this auto &self, int node, int parent) -> void {
      tin[node] = ++t;
      up[node][0] = parent;
      depth[node] = depth[parent] + 1;

      for (const auto &v : g[node])
        if (v != parent)
          self(v, node);

      tout[node] = t;
    };

    flatten(0, 0);

    for (int j = 1; j < LOG_JUMPS; ++j)
      for (int i = 0; i < n; ++i)
        up[i][j] = up[up[i][j - 1]][j - 1];

    const auto lca = [&depth, &LOG_JUMPS, &up](int u, int v) {
      if (depth[u] < depth[v])
        swap(u, v);

      int diff = depth[u] - depth[v];
      for (int j = 0; j < LOG_JUMPS; ++j)
        if ((diff >> j) & 1)
          u = up[u][j];

      if (u == v)
        return u;

      for (int j = LOG_JUMPS - 1; j >= 0; --j)
        if (up[u][j] != up[v][j])
          u = up[u][j], v = up[v][j];

      return up[u][0];
    };

    const auto encode = [](const char &c) -> int { return 1 << c - 'a'; };

    BIT bit(n);
    for (int i = 0; i < n; ++i)
      bit.updateRange(tin[i], tout[i], encode(s[i]));

    vector<bool> ans;
    for (const string &q : queries) {
      stringstream ss(q);
      string op;
      int u;
      ss >> op >> u;

      if (op == "update") {
        char c;
        ss >> c;
        bit.updateRange(tin[u], tout[u], encode(s[u]) ^ encode(c));
        s[u] = c;
      } else {
        int v;
        ss >> v;
        int mask = bit.query(tin[u]) ^ bit.query(tin[v]) ^ encode(s[lca(u, v)]);
        ans.push_back(__builtin_popcount(mask) <= 1);
      }
    }

    return ans;
  }
};
