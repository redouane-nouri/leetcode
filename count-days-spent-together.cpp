/**
 * @author Redouane Nouri
 */

#include <bits/stdc++.h>

using namespace std;

class Solution {
  static constexpr int daysBeforeMonth[] = {0,   31,  59,  90,  120, 151,
                                            181, 212, 243, 273, 304, 334};

public:
  int countDaysTogether(const string &arriveAlice, const string &leaveAlice,
                        const string &arriveBob, const string &leaveBob) {
    const auto toDays = [](const string &mm_dd) -> int {
      return daysBeforeMonth[stoi(mm_dd.substr(0, 2)) - 1] +
             stoi(mm_dd.substr(3));
    };

    return max(0, min(toDays(leaveAlice), toDays(leaveBob)) -
                      max(toDays(arriveAlice), toDays(arriveBob)) + 1);
  }
};
