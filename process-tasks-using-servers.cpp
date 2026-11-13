/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;
using PLI = pair<long long, int>;
using PII = pair<int, int>;

class Solution {
public:
  vector<int> assignTasks(vector<int> &servers, vector<int> &tasks) {
    const int N = servers.size(), M = tasks.size();
    priority_queue<PLI, vector<PLI>, greater<PLI>> busy;
    priority_queue<PII, vector<PII>, greater<PII>> idle;

    for (int i = 0; i < N; ++i)
      idle.emplace(servers[i], i);

    long long ts = 0;
    const auto release = [&busy, &ts, &servers, &idle]() -> void {
      while (!busy.empty() && busy.top().first <= ts) {
        const int &i = busy.top().second;
        idle.emplace(servers[i], i);
        busy.pop();
      }
    };

    vector<int> ans;
    for (int i = 0; i < M; ++i) {
      if (ts < i)
        ts = i;

      release();

      if (idle.empty()) {
        ts = busy.top().first;
        release();
      }

      ans.push_back(idle.top().second);
      busy.emplace(ts + tasks[i], idle.top().second);
      idle.pop();
    }

    return ans;
  }
};
