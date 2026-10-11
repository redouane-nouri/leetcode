/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  unordered_set<string> res;
  string curr = "", str;

  void solve(int i, int open, int unmatchedOpen, int unmatchedClose) {
    if (i == str.size()) {
      if (!open && !unmatchedOpen && !unmatchedClose)
        res.insert(curr);

      return;
    }

    const char &c = str[i];
    switch (c) {
    case '(':
      if (unmatchedOpen)
        solve(i + 1, open, unmatchedOpen - 1, unmatchedClose);

      curr.push_back(c);
      solve(i + 1, open + 1, unmatchedOpen, unmatchedClose);
      curr.pop_back();
      break;

    case ')':
      if (unmatchedClose)
        solve(i + 1, open, unmatchedOpen, unmatchedClose - 1);

      if (open) {
        curr.push_back(c);
        solve(i + 1, open - 1, unmatchedOpen, unmatchedClose);
        curr.pop_back();
      }
      break;

    default:
      curr.push_back(c);
      solve(i + 1, open, unmatchedOpen, unmatchedClose);
      curr.pop_back();
    }
  }

public:
  vector<string> removeInvalidParentheses(string s) {
    int unmatchedOpen = 0, unmatchedClose = 0;

    for (const char &c : s)
      switch (c) {
      case '(':
        ++unmatchedOpen;
        break;

      case ')':
        unmatchedOpen ? --unmatchedOpen : ++unmatchedClose;
        break;
      }

    if (!unmatchedOpen && !unmatchedClose)
      return {s};

    str = move(s);
    solve(0, 0, unmatchedOpen, unmatchedClose);

    return {res.begin(), res.end()};
  }
};
