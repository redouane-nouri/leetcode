/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  bool canFinish(int numCourses, vector<vector<int>> &prerequisites) {
    vector<vector<int>> adj(numCourses);
    vector<int> indegree(numCourses, 0);

    for (const auto &p : prerequisites)
      adj[p[1]].push_back(p[0]), ++indegree[p[0]];

    queue<int> q;
    for (int i = 0; i < numCourses; ++i)
      if (indegree[i] == 0)
        q.push(i);

    int finished = 0;
    while (!q.empty()) {
      int currCourse = q.front();
      q.pop();
      ++finished;

      for (const int &freedCourse : adj[currCourse])
        if (--indegree[freedCourse] == 0)
          q.push(freedCourse);
    }

    return finished == numCourses;
  }
};
