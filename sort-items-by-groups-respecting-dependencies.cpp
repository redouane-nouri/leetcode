/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<int> sortItems(int n, int m, vector<int> &group,
                        vector<vector<int>> &beforeItems) {
    for (int i = 0; i < n; ++i)
      if (group[i] == -1)
        group[i] = m++;

    vector<vector<int>> grpGrph(m), itmGrph(n);
    vector<int> grpInDgr(m, 0), itmInDgr(n, 0);

    vector<unordered_set<int>> grpEdgs(m);

    for (int v = 0; v < n; ++v) {
      for (const int &U : beforeItems[v]) {
        itmGrph[U].push_back(v);
        ++itmInDgr[v];

        const int &grpU = group[U], &grpV = group[v];

        if (grpU != grpV && grpEdgs[grpU].insert(grpV).second)
          grpGrph[grpU].push_back(grpV), ++grpInDgr[grpV];
      }
    }

    const auto topoSort = [](vector<vector<int>> &grph,
                             vector<int> &inDgr) -> vector<int> {
      vector<int> order;
      queue<int> q;

      for (int i = 0; i < inDgr.size(); ++i)
        if (inDgr[i] == 0)
          q.push(i);

      while (!q.empty()) {
        const int &U = q.front();

        order.push_back(U);

        for (const int &V : grph[U])
          if (!--inDgr[V])
            q.push(V);

        q.pop();
      }

      if (order.size() != grph.size())
        return {};

      return order;
    };

    auto grpOrdr = topoSort(grpGrph, grpInDgr);
    if (grpOrdr.empty())
      return {};

    auto itmOrdr = topoSort(itmGrph, itmInDgr);
    if (itmOrdr.empty())
      return {};

    vector<vector<int>> grpBckt(m);
    for (const int &itm : itmOrdr)
      grpBckt[group[itm]].push_back(itm);

    vector<int> ans;
    ans.reserve(n);
    for (const int &grp : grpOrdr)
      for (const int &itm : grpBckt[grp])
        ans.push_back(itm);

    return ans;
  }
};
