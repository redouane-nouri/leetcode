/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int findTheDistanceValue(vector<int> &arr1, vector<int> &arr2, int d) {
    sort(arr2.begin(), arr2.end());

    int ans = 0;

    for (const int &x : arr1) {
      const int idx = lower_bound(arr2.begin(), arr2.end(), x) - arr2.begin();
      bool valid = true;

      if (idx < arr2.size() && arr2[idx] - x <= d)
        valid = false;

      if (idx > 0 && x - arr2[idx - 1] <= d)
        valid = false;

      ans += valid;
    }

    return ans;
  }
};
