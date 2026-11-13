/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using ll = long long;
using PLI = pair<ll, int>;

class Solution {
public:
  vector<int> busiestServers(int k, vector<int> &arrival, vector<int> &load) {
    set<int> free;
    for (int i = 0; i < k; ++i)
      free.insert(free.end(), i);

    priority_queue<PLI, vector<PLI>, greater<PLI>> busy;
    vector<int> cnt(k, 0);

    const int N = arrival.size();

    for (int i = 0; i < N; ++i) {
      ll t = arrival[i];

      while (!busy.empty() && busy.top().first <= t)
        free.insert(busy.top().second), busy.pop();

      if (free.empty())
        continue;

      auto it = free.lower_bound(i % k);
      if (it == free.end())
        it = free.begin();

      ++cnt[*it];
      busy.emplace(t + load[i], *it);
      free.erase(it);
    }

    const int mx = *max_element(cnt.begin(), cnt.end());
    vector<int> res;

    for (int i = 0; i < k; ++i)
      if (cnt[i] == mx)
        res.push_back(i);

    return res;
  }
};
