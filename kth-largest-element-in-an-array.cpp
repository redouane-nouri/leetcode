/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  vector<int> data;

  pair<int, int> partition(const int &L, const int &R) {
    const int PIVOT = data[R];
    int i = L, lt = L, gt = R;

    while (i <= gt)
      if (data[i] < PIVOT)
        swap(data[lt++], data[i++]);
      else if (data[i] > PIVOT)
        swap(data[i], data[gt--]);
      else
        ++i;

    return {lt, gt};
  }

  int quickSelect(const int &L, const int &R, const int &TRGT) {
    const auto &[lt, gt] = partition(L, R);

    if (TRGT >= lt && TRGT <= gt)
      return data[TRGT];

    if (TRGT < lt)
      return quickSelect(L, lt - 1, TRGT);

    return quickSelect(gt + 1, R, TRGT);
  }

public:
  int findKthLargest(vector<int> &nums, int k) {
    data = move(nums);

    return quickSelect(0, data.size() - 1, data.size() - k);
  }
};
