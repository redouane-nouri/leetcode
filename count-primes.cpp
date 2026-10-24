/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  vector<bool> primeSieve(const int &N) {
    vector<bool> isPrime(N, true);

    if (N > 0)
      isPrime[0] = false;

    if (N > 1)
      isPrime[1] = false;

    for (int i = 2; i * i < N; ++i)
      if (isPrime[i])
        for (int j = i * i; j < N; j += i)
          isPrime[j] = false;

    return isPrime;
  }

public:
  int countPrimes(int n) {
    vector<bool> isPrime = primeSieve(n);
    int ans = 0;

    for (int i = 2; i < n; ++i)
      if (isPrime[i])
        ++ans;

    return ans;
  }
};
