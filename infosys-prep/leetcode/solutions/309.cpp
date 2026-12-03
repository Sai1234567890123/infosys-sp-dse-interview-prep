// LC 309 Best Time to Buy and Sell Stock with Cooldown
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int hold = INT_MIN / 2;   // holding a share at end of day
        int sold = INT_MIN / 2;   // sold today (tomorrow is cooldown)
        int rest = 0;             // no share, free to buy tomorrow
        for (int p : prices) {
            int newHold = max(hold, rest - p);   // keep holding, or buy (only from rest)
            int newSold = hold + p;              // sell the share held
            int newRest = max(rest, sold);       // stay idle, or finish cooldown
            hold = newHold; sold = newSold; rest = newRest;
        }
        return max(sold, rest);
    }
};
// ---- tests ----
int brute(const vector<int>& p, int i, int st) {  // st 0 free, 1 holding, 2 cooldown
    if (i == (int)p.size()) return 0;
    if (st == 2) return brute(p, i + 1, 0);
    int r = brute(p, i + 1, st);
    if (st == 0) r = max(r, -p[i] + brute(p, i + 1, 1)); else r = max(r, p[i] + brute(p, i + 1, 2));
    return r;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,3,0,2}; ok &= Solution().maxProfit(a) == 3; }
    { vector<int> a{1}; ok &= Solution().maxProfit(a) == 0; }
    mt19937 rng(309);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 10;
        if (Solution().maxProfit(a) != brute(a, 0, 0)) ok = false;
    }
    cout << (ok ? "OK 309" : "FAIL 309") << "\n";
}
