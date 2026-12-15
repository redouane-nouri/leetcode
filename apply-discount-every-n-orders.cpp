/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Cashier {
  unordered_map<int, int> price;
  int cnt, n, dis;

public:
  Cashier(int n, int discount, vector<int> &products, vector<int> &prices)
      : n(n), dis(discount), cnt(0) {
    for (int i = 0; i < products.size(); ++i)
      price[products[i]] = prices[i];
  }

  double getBill(vector<int> product, vector<int> amount) {
    ++cnt;

    double tot = 0;

    for (int i = 0; i < product.size(); ++i)
      tot += price[product[i]] * amount[i];

    if (cnt % n == 0)
      tot -= tot * dis / 100;

    return tot;
  }
};
