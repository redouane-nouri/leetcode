/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class ProductOfNumbers {
  vector<int> nums;

public:
  ProductOfNumbers() { nums.push_back(1); }

  void add(int num) {
    num == 0 ? (nums.clear(), nums.push_back(1))
             : (nums.push_back(nums.back() * num));
  }

  int getProduct(int k) {
    if (k >= nums.size())
      return 0;

    return nums.back() / nums[nums.size() - k - 1];
  }
};
