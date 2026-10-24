/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  string maxSumOfSquares(int num, int sum) {
    if (sum > num * 9)
      return "";

    string ans(sum / 9, '9');

    const int R = sum % 9;

    if (R)
      ans.push_back('0' + R);

    ans.append(num - ans.size(), '0');

    return ans;
  }
};
