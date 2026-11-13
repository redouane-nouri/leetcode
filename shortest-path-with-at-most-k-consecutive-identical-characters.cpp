/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

class Solution {
public:
  int shortestPath(int n, vector<vector<int>> &edges, string labels, int k) {
    vector<vector<pair<int, int>>> g(n);

    for (const auto &e : edges)
      g[e[0]].push_back({e[1], e[2]});

    vector dist(n, vector<ll>(k + 1, LLONG_MAX));

    priority_queue<tuple<ll, int, int>, vector<tuple<ll, int, int>>, greater<>>
        pq;

    dist[0][1] = 0;
    pq.push({0, 0, 1});

    while (!pq.empty()) {
      auto [d, u, run] = pq.top();
      pq.pop();

      if (d > dist[u][run])
        continue;

      for (const auto &[v, w] : g[u]) {
        const int newRun = (labels[v] == labels[u]) ? run + 1 : 1;
        if (newRun > k)
          continue;

        if (d + w < dist[v][newRun]) {
          dist[v][newRun] = d + w;
          pq.push({dist[v][newRun], v, newRun});
        }
      }
    }

    ll ans = LLONG_MAX;
    for (int run = 1; run <= k; ++run)
      ans = min(ans, dist[n - 1][run]);

    return ans == LLONG_MAX ? -1 : ans;
  }
};
