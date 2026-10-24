/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int minSwaps(vector<int> &nums) {
    const auto digitSum = [](int x) {
      int sum = 0;
      while (x)
        sum += x % 10, x /= 10;

      return sum;
    };

    const int N = nums.size();

    vector<pair<int, int>> sorted;
    unordered_map<int, int> pos;

    for (int i = 0; i < N; ++i)
      sorted.push_back({digitSum(nums[i]), nums[i]}), pos[nums[i]] = i;

    sort(sorted.begin(), sorted.end());

    vector<bool> visited(N, false);
    int swaps = 0;

    for (int i = 0; i < N; ++i) {
      if (visited[i] || pos[sorted[i].second] == i)
        continue;

      int len = 0, j = i;

      while (!visited[j]) {
        visited[j] = true;
        j = pos[sorted[j].second];
        ++len;
      }

      swaps += len - 1;
    }

    return swaps;
  }
};
