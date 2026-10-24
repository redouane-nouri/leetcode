/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  int rob(vector<int> &nums) {
    int prevBest = 0, best = 0;

    for (const int &x : nums) {
      int newBest = max(best, prevBest + x);
      prevBest = best;
      best = newBest;
    }

    return best;
  }
};
