/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
  int candyDistribution(int numAdults, int numChildren) {
    return 5 * min(numChildren >> 3, (numAdults + numChildren) / 12);
  }
};
