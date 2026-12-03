// LC 2064 Minimized Maximum of Products Distributed to Any Store
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimizedMaximum(int n, vector<int>& quantities) {
        // feasible(x): with at most x items per store, type q needs ceil(q/x) stores
        auto feasible = [&](int x) {
            long long stores = 0;
            for (int q : quantities) stores += (q + x - 1) / x;
            return stores <= n;
        };
        int lo = 1, hi = *max_element(quantities.begin(), quantities.end());
        while (lo < hi) {                       // smallest feasible x (feasibility is monotone)
            int mid = lo + (hi - lo) / 2;
            if (feasible(mid)) hi = mid; else lo = mid + 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(int n, vector<int> &q) {
    for (int x = 1; ; x++) { long long s = 0; for (int v : q) s += (v + x - 1) / x; if (s <= n) return x; }
}
int main() {
    bool ok = true;
    { vector<int> q{11,6}; ok &= Solution().minimizedMaximum(6, q) == 3; }
    { vector<int> q{15,10,10}; ok &= Solution().minimizedMaximum(7, q) == 5; }
    { vector<int> q{100000}; ok &= Solution().minimizedMaximum(1, q) == 100000; }
    mt19937 rng(2064);
    for (int it = 0; it < 500 && ok; it++) {
        int m = 1 + rng() % 5, n = m + rng() % 8; vector<int> q(m); for (auto &x : q) x = 1 + rng() % 30;
        if (Solution().minimizedMaximum(n, q) != brute(n, q)) { ok = false; cout << "FAIL 2064 brute\n"; }
    }
    cout << (ok ? "OK 2064" : "FAIL 2064") << "\n";
}
