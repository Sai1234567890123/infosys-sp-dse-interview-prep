// LC 2110 Number of Smooth Descent Periods of a Stock
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long getDescentPeriods(vector<int>& prices) {
        long long ans = 0, run = 0;   // run = number of smooth periods ending at day i
        for (int i = 0; i < (int)prices.size(); i++) {
            if (i > 0 && prices[i - 1] - prices[i] == 1) run++;   // extend every period ending at i-1, plus [i]
            else run = 1;                                         // only [i] itself
            ans += run;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> p) {
    long long c = 0; int n = p.size();
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool good = true;
        for (int t = i + 1; t <= j; t++) if (p[t - 1] - p[t] != 1) good = false;
        c += good;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<int> p{3,2,1,4}; ok &= Solution().getDescentPeriods(p) == 7; }
    { vector<int> p{8,6,7,7}; ok &= Solution().getDescentPeriods(p) == 4; }
    { vector<int> p{1}; ok &= Solution().getDescentPeriods(p) == 1; }
    mt19937 rng(2110);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> p(n);
        for (auto &x : p) x = 1 + rng() % 5;
        if (Solution().getDescentPeriods(p) != brute(p)) { ok = false; cout << "FAIL 2110 brute\n"; }
    }
    cout << (ok ? "OK 2110" : "FAIL 2110") << "\n";
}
