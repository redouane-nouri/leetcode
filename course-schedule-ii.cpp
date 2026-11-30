/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> findOrder(int numCourses, vector<vector<int>> &prerequisites) {
    vector<vector<int>> adj(numCourses);
    vector<int> indegree(numCourses);

    for (const auto &p : prerequisites)
      adj[p[1]].push_back(p[0]), ++indegree[p[0]];

    queue<int> q;
    for (int i = 0; i < numCourses; ++i)
      if (indegree[i] == 0)
        q.push(i);

    vector<int> ans;
    while (!q.empty()) {
      const int &curr = q.front();

      for (const auto &x : adj[curr])
        if (--indegree[x] == 0)
          q.push(x);

      ans.push_back(curr);
      q.pop();
    }

    return ans.size() == numCourses ? ans : vector<int>();
  }
};
