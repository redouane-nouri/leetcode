/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string decryptMessage(string s) {
    istringstream iss(s);
    string token, ans;

    ans.reserve(s.size());

    while (iss >> token) {
      int i = token.find('#'), shift = stoi(token.substr(i + 1)) % 26;
      string word = token.substr(0, i);

      for (char &c : word) {
        c -= shift;

        if (c < 'a')
          c += 26;
      }

      if (!ans.empty())
        ans += ' ';

      ans += word;
    }

    return ans;
  }
};
