/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class KMP {
  vector<int> pattern;
  vector<int> lps;

  vector<int> buildLPS(const vector<int> &pattern) {
    const int N = pattern.size();
    int prefixLen = 0, i = 1;
    vector<int> lps(N);

    lps[0] = 0;

    while (i < N)
      if (pattern[i] == pattern[prefixLen])
        ++prefixLen, lps[i] = prefixLen, ++i;
      else
        prefixLen ? (prefixLen = lps[prefixLen - 1]) : (lps[i] = 0, ++i);

    return lps;
  }

public:
  KMP(const vector<int> &p) : pattern(p) { lps = buildLPS(pattern); }

  int search(const vector<int> &nums) {
    const int N = nums.size(), M = pattern.size();

    if (!M)
      return -1;

    int i = 0, j = 0;
    while (i < N) {
      if (nums[i] == pattern[j]) {
        ++i, ++j;
        if (j == M)
          return i - j;
      } else {
        j ? j = lps[j - 1] : ++i;
      }
    }

    return -1;
  }
};

class Solution {
public:
  int sortableIntegers(vector<int> &nums) {
    const int N = nums.size();
    vector<int> facs;

    for (int x = 1; x * x <= N; ++x) {
      if (N % x == 0) {
        facs.push_back(x);

        if (N / x != x)
          facs.push_back(N / x);
      }
    }

    vector<int> target = nums;
    sort(target.begin(), target.end());

    auto achievable = [](const vector<int> &source, const vector<int> &target) {
      vector<int> doubled = source;
      doubled.insert(doubled.end(), source.begin(), source.end());

      KMP kmp(target);
      return kmp.search(doubled) != -1;
    };

    int ans = 0;

    for (const int &d : facs) {
      bool isAchievable = true;

      for (int l = 0; l < N; l += d) {
        int end = l + d;

        vector<int> numSub(nums.begin() + l, nums.begin() + end),
            tarSub(target.begin() + l, target.begin() + end);

        if (!achievable(numSub, tarSub)) {
          isAchievable = false;
          break;
        }
      }

      if (isAchievable)
        ans += d;
    }

    return ans;
  }
};
