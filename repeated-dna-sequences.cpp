/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  vector<string> findRepeatedDnaSequences(string s) {
    const int N = s.size();

    if (N < 10)
      return {};

    const auto encode = [](const char &c) -> int {
      switch (c) {
      case 'A':
        return 0;
      case 'C':
        return 1;
      case 'G':
        return 2;
      default:
        return 3;
      }
    };

    int seq = 0;
    for (int i = 0; i < 10; ++i)
      seq = seq << 2 | encode(s[i]);

    unordered_map<int, int> freq;
    vector<string> ans;
    const int MASK = (1 << 20) - 1;

    ++freq[seq];

    for (int i = 10; i < N; ++i) {
      seq = (seq << 2 | encode(s[i])) & MASK;

      ++freq[seq];

      if (freq[seq] == 2)
        ans.push_back(s.substr(i - 9, 10));
    }

    return ans;
  }
};
