/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
  int val;
  TreeNode *left;
  TreeNode *right;
  TreeNode() : val(0), left(nullptr), right(nullptr) {}
  TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
  TreeNode(int x, TreeNode *left, TreeNode *right)
      : val(x), left(left), right(right) {}
};

class Solution {
public:
  vector<int> rightSideView(TreeNode *root) {
    if (!root)
      return {};

    vector<int> ans;
    queue<TreeNode *> q;
    q.push(root);

    while (!q.empty()) {
      const int N = q.size();

      for (int i = 1; i <= N; ++i) {
        auto &f = q.front();

        if (i == N)
          ans.push_back(f->val);

        if (f->left)
          q.push(f->left);

        if (f->right)
          q.push(f->right);

        q.pop();
      }
    }

    return ans;
  }
};
