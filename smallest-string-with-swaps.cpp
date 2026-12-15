/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

struct DSU {
  vector<int> parent, size;
  vector<list<int>> groups;

  DSU(const int &N) : parent(N), size(N, 1), groups(N) {
    for (int i = 0; i < N; ++i)
      parent[i] = i, groups[i].push_back(i);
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

      size[u] += size[v];
      groups[u].splice(groups[u].end(), groups[v]);
      parent[v] = u;
    }
  }
};

class Solution {
public:
  string smallestStringWithSwaps(string s, vector<vector<int>> &pairs) {
    const int N = s.size();
    DSU dsu(N);

    for (const auto &p : pairs)
      dsu.unite(p[0], p[1]);

    for (auto &g : dsu.groups) {
      string t;
      t.reserve(g.size());

      for (const int &i : g)
        t.push_back(s[i]);

      sort(t.begin(), t.end());
      g.sort();

      auto it = g.begin();
      for (const char &c : t)
        s[*it++] = c;
    }

    return s;
  }
};
