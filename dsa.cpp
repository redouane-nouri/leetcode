/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

int eucMod(const int &a, const int &mod) {
  return (a % mod + abs(mod)) % abs(mod);
};

ll encode(int a, int b) { return (ll)a << 32 | (unsigned int)b; }

/*
Computes (b^e) % m using binary exponentiation.

- b: base
- e: exponent (must be >= 0)
- m: modulo value

Returns: (b raised to power e) modulo m
Time complexity: O(log e)
*/
ll expo(ll b, ll e, const ll m) {
  ll r = 1;

  while (e) {
    if (e & 1)
      r = r * b % m;

    b = b * b % m;
    e >>= 1;
  }

  return r;
}

ll inv(ll v, ll m) { return expo(v, m - 2, m); }

struct DSU {
  // uncomment to use values not indices
  // unordered_map<int, int> parent, size;
  vector<int> parent, size;

  DSU(const int &N) : parent(N), size(N, 1) {
    iota(parent.begin(), parent.end(), 0);
  }

  /*
   DSU(const vector<int> &nums) {
    for (const int& num : nums) {
      parent[num] = num;
      size[num] = 1;
    }
  }
  */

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

struct TrieNode {
  char c;
  TrieNode *child;
  TrieNode *next;
  bool isEnd;
  TrieNode(char c = '\0') : c(c), child(nullptr), next(nullptr), isEnd(false) {}
};

class Trie {
  TrieNode *root;

public:
  Trie() { root = new TrieNode(); }

  void insert(const string &s) {
    TrieNode *node = root;

    for (const char &c : s) {
      TrieNode *cur = node->child;

      while (cur && cur->c != c)
        cur = cur->next;

      if (!cur) {
        cur = new TrieNode(c);
        cur->next = node->child;
        node->child = cur;
      }

      node = cur;
    }

    node->isEnd = true;
  }

  bool query(const string &s, const bool &isPrefix = false) {
    TrieNode *node = root;

    for (const char &c : s) {
      node = node->child;

      while (node && node->c != c)
        node = node->next;

      if (!node)
        return false;
    }

    return isPrefix || node->isEnd;
  }

  // implement the rest of functions as needed
};
// this uses heap indexing, want memo optimization, use preorder (euler tour)
// indexing
class SegmentTree {
  int n;
  vector<int> tree;

  int merge(const int &a, const int &b) const {
    return max(a, b); // change to min or sum if needed
  }

  int identity() const {
    return INT_MIN; // INT_MAX for min, 0 for sum
  }

  void build(const int &node, const int &l, const int &r,
             const vector<int> &data) {
    if (l == r) {
      tree[node] = data[l];
      return;
    }

    const int mid = (l + r) >> 1;

    build(node << 1, l, mid, data);
    build(node << 1 | 1, mid + 1, r, data);

    tree[node] = merge(tree[node << 1], tree[node << 1 | 1]);
  }

  int query(const int &node, const int &l, const int &r, const int &ql,
            const int &qr) const {
    if (qr < l || r < ql)
      return identity();

    if (ql <= l && r <= qr)
      return tree[node];

    const int mid = (l + r) >> 1;

    return merge(query(node << 1, l, mid, ql, qr),
                 query(node << 1 | 1, mid + 1, r, ql, qr));
  }

  void update(const int &node, const int &l, const int &r, const int &idx,
              const int &val) {
    if (l == r) {
      tree[node] = val;
      return;
    }

    const int mid = (l + r) >> 1;

    if (idx <= mid)
      update(node << 1, l, mid, idx, val);
    else
      update(node << 1 | 1, mid + 1, r, idx, val);

    tree[node] = merge(tree[node << 1], tree[node << 1 | 1]);
  }
  // size = 2 * P, P = smallest power of two >= n (leaves of the padded perfect
  // tree)
  //
  // __lg(n - 1) + 1 = log2(P); n - 1 so exact powers of two don't round up
  // again (n = 8: __lg(8) = 3 would give P = 16, __lg(7) = 2 gives P = 8)
  //
  // +2 total: +1 gives P, +1 more doubles it to 2P (1-indexed)
  //
  // requires n > 1: __lg(0) is undefined
  static int treeSize(const int &n) {
    assert(n > 1);
    return 1 << __lg(n - 1) + 2;
  }

public:
  SegmentTree(const vector<int> &data) : n(data.size()), tree(treeSize(n)) {
    build(1, 0, n - 1, data);
  }

  int query(const int &l, const int &r) const {
    assert(0 <= l && l <= r && r < n);
    return query(1, 0, n - 1, l, r);
  }

  void update(const int &idx, const int &val) {
    assert(0 <= idx && idx < n);
    update(1, 0, n - 1, idx, val);
  }
};

// 1-indexed
class BIT {
  int n;
  vector<int> tree;

  // isolate the lowest set bit
  static int lowbit(const int &i) { return i & -i; }

  int prefix(int i) const {
    int sum = 0;

    while (i > 0)
      sum += tree[i], i -= lowbit(i);

    return sum;
  }

public:
  BIT(const vector<int> &data) : n(data.size()), tree(data.size() + 1) {
    assert(n > 0);

    for (int i = 1; i <= n; ++i) {
      tree[i] += data[i - 1];

      const int parent = i + lowbit(i);

      if (parent <= n)
        tree[parent] += tree[i];
    }
  }

  void add(const int &idx, const int &delta) {
    assert(1 <= idx && idx <= n);

    for (int i = idx; i <= n; i += lowbit(i))
      tree[i] += delta;
  }

  int query(const int &l, const int &r) const {
    assert(1 <= l && l <= r && r <= n);

    return prefix(r) - prefix(l - 1);
  }
};

class SparseTable {
  vector<vector<int>> table;

  int merge(const int a, const int b) const { return max(a, b); }

  void build(const vector<int> &data) {
    const int N = data.size(), M = __lg(N) + 1;
    table.assign(M, vector<int>(N));

    for (int i = 0; i < N; i++)
      table[0][i] = data[i];

    for (int i = 1; i < M; i++)
      for (int j = 0; j + (1 << i) <= N; j++)
        table[i][j] = merge(table[i - 1][j], table[i - 1][j + (1 << (i - 1))]);
  }

public:
  SparseTable(const vector<int> &data) { build(data); }

  int query(const int l, const int r) const {
    const int k = __lg(r - l + 1);

    return merge(table[k][l], table[k][r - (1 << k) + 1]);
  }
};

class BinaryLifting {
  vector<vector<int>> up;

  void build(const vector<int> &next) {
    const int N = next.size(), M = __lg(N) + 1;

    up.assign(M, vector<int>(N));
    up[0] = next;

    for (int i = 1; i < M; i++)
      for (int j = 0; j < N; j++)
        up[i][j] = up[i - 1][up[i - 1][j]];
  }

public:
  BinaryLifting(const vector<int> &next) { build(next); }

  int query(const int from, const int to) const {
    if (from == to)
      return 0;

    int cur = from, jumps = 0;

    for (int i = up.size() - 1; i >= 0; i--)
      if (up[i][cur] < to)
        jumps += 1 << i, cur = up[i][cur];

    return (up[0][cur] >= to) ? jumps + 1 : -1;
  }
};

class LCA {
  vector<vector<int>> graph, ancestor;
  vector<int> depth;
  int ancestorMaxDepth;

  void calcDepth(const int node, const int parent) {
    ancestor[node][0] = parent;

    for (auto &neighbor : graph[node]) {
      if (neighbor == parent)
        continue;

      depth[neighbor] = depth[node] + 1;
      calcDepth(neighbor, node);
    }
  }

  int lca(int u, int v) {
    if (depth[u] > depth[v])
      swap(u, v);

    for (int jump = ancestorMaxDepth - 1; jump >= 0; --jump)
      if (depth[u] <= depth[ancestor[v][jump]])
        v = ancestor[v][jump];

    if (u == v)
      return u;

    for (int jump = ancestorMaxDepth - 1; jump >= 0; --jump)
      if (ancestor[u][jump] != ancestor[v][jump])
        u = ancestor[u][jump], v = ancestor[v][jump];

    return ancestor[u][0];
  }

public:
  LCA(const vector<vector<int>> &edges) {
    const int numNodes = edges.size() + 1;
    ancestorMaxDepth = __lg(numNodes) + 1;

    // +1 because 1-indexed
    depth.resize(numNodes + 1);
    graph.resize(numNodes + 1);
    ancestor.resize(numNodes + 1, vector<int>(ancestorMaxDepth, 0));

    for (auto &e : edges)
      graph[e[0]].push_back(e[1]), graph[e[1]].push_back(e[0]);

    calcDepth(1, 1);

    for (int jump = 1; jump < ancestorMaxDepth; ++jump)
      for (int u = 1; u <= numNodes; ++u)
        ancestor[u][jump] = ancestor[ancestor[u][jump - 1]][jump - 1];
  }

  int dist(const int u, const int v) {
    return depth[u] + depth[v] - (depth[lca(u, v)] << 1);
  }
};

class KMP {
  string pattern;
  vector<int> lps;

  vector<int> buildLPS(string &pattern) {
    const int N = pattern.size();
    int prefixLen = 0, i = 1;
    vector<int> lps(N);

    lps[0] = 0;

    while (i < N)
      if (pattern[i] == pattern[prefixLen])
        ++prefixLen, lps[i] = prefixLen, ++i;
      else
        prefixLen ? (prefixLen = lps[prefixLen - 1]) : (lps[i] = 0, ++i);

    return lps;
  }

public:
  KMP(const string &p) : pattern(p) { lps = buildLPS(pattern); }

  vector<int> search(const string &text) {
    vector<int> matches;
    const int N = text.size(), M = pattern.size();

    if (!M)
      return matches;

    int i = 0, j = 0;
    while (i < N) {
      if (text[i] == pattern[j]) {
        ++i, ++j;
        if (j == M)
          matches.push_back(i - j), j = lps[j - 1];
      } else {
        j ? j = lps[j - 1] : ++i;
      }
    }

    return matches;
  }
};

vector<int> dijkstra(const int N, vector<vector<pair<int, int>>> &graph,
                     const int src) {
  vector<int> dist(N, INT_MAX);
  priority_queue<pair<int, int>, vector<pair<int, int>>,
                 greater<pair<int, int>>>
      pq;

  dist[src] = 0;
  pq.push({0, src});

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (d != dist[u])
      continue;

    for (auto &[v, w] : graph[u])
      if (dist[v] > d + w)
        dist[v] = d + w, pq.push({dist[v], v});
  }

  return dist;
}

vector<int> zeroOneBFS(const int N, vector<vector<pair<int, int>>> &graph,
                       const int src) {
  vector<int> dist(N, INT_MAX);
  deque<int> dq;

  dist[src] = 0;
  dq.push_front(src);

  while (!dq.empty()) {
    int u = dq.front();
    dq.pop_front();

    for (auto &[v, w] : graph[u]) {
      if (dist[v] > dist[u] + w) {
        dist[v] = dist[u] + w;

        if (w == 0)
          dq.push_front(v);
        else
          dq.push_back(v);
      }
    }
  }

  return dist;
}

ll combination(int n, int k) {
  if (k > n || k < 0)
    return 0;

  k = min(k, n - k);

  ll res = 1;
  for (int i = 1; i <= k; i++)
    res = res * (n - k + i) / i;

  return res;
}

bool isPrime(const int &x) {
  if (x <= 1)
    return false;

  if (x == 2 || x == 3)
    return true;

  if (x % 2 == 0 || x % 3 == 0)
    return false;
  // After excluding multiples of 2 and 3, the only possible divisors are of the
  // form 6k-1 or 6k+1
  for (int i = 5; i * i <= x; i += 6)
    if (x % i == 0 || x % (i + 2) == 0)
      return false;

  return true;
}

// 0 to N exclusive
vector<bool> primeSieve(const int &N) {
  vector<bool> isPrime(N, true);

  if (N > 0)
    isPrime[0] = false;

  if (N > 1)
    isPrime[1] = false;

  for (int i = 2; i * i < N; ++i)
    if (isPrime[i])
      for (int j = i * i; j < N; j += i)
        isPrime[j] = false;

  return isPrime;
}

vector<ll> dijkstra(int src, const vector<vector<pair<int, int>>> &g) {
  vector<long long> dist(g.size(), LLONG_MAX);

  priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>>
      pq;

  dist[src] = 0;
  pq.push({0, src});

  while (!pq.empty()) {
    auto [d, u] = pq.top();
    pq.pop();

    if (d > dist[u])
      continue;

    for (const auto &[v, w] : g[u]) {
      if (dist[u] + w < dist[v]) {
        dist[v] = dist[u] + w;
        pq.push({dist[v], v});
      }
    }
  }
  return dist;
}
