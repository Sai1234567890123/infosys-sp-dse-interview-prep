// LC 1798 Maximum Number of Consecutive Values You Can Make
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int getMaximumConsecutive(vector<int>& coins) {
        sort(coins.begin(), coins.end());
        int reach = 1;                 // we can make every value in [0, reach)
        for (int c : coins) {
            if (c > reach) break;      // value 'reach' can never be made: gap
            reach += c;                // [0,reach) shifted by c covers [c, reach+c)
        }
        return reach;                  // count of values 0..reach-1
    }
};
// ---- tests ----
int brute(vector<int> c) {
    set<int> s{0};
    for (int x : c) { set<int> t = s; for (int v : s) t.insert(v + x); s = t; }
    int k = 0; while (s.count(k)) k++;
    return k;
}
int main() {
    bool ok = true;
    { vector<int> c{1,3}; ok &= Solution().getMaximumConsecutive(c) == 2; }
    { vector<int> c{1,1,1,4}; ok &= Solution().getMaximumConsecutive(c) == 8; }
    { vector<int> c{1,4,10,3,1}; ok &= Solution().getMaximumConsecutive(c) == 20; }
    mt19937 rng(23);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> c(n); for (auto &x : c) x = 1 + rng() % 8;
        auto c2 = c;
        if (Solution().getMaximumConsecutive(c2) != brute(c)) { ok = false; cout << "FAIL 1798 case\n"; }
    }
    cout << (ok ? "OK 1798" : "FAIL 1798") << "\n";
}
