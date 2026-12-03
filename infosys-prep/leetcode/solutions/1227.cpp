// LC 1227 Airplane Seat Assignment Probability
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double nthPersonGetsNthSeat(int n) {
        // Whoever picks randomly either takes seat 1 (all fine), seat n (last loses),
        // or passes the problem on; by symmetry seats 1 and n are equally likely to be hit first.
        return n == 1 ? 1.0 : 0.5;
    }
};
// ---- tests ----
// exact brute: probability by recursion over who sits where
double brute(int n) {
    vector<int> taken(n + 1, 0);
    function<double(int)> go = [&](int p) -> double {   // passenger p boards
        if (p > n) return 1.0;
        if (p != 1 && !taken[p]) { taken[p] = 1; double r = go(p + 1); taken[p] = 0; return r; }
        vector<int> fr; for (int s = 1; s <= n; s++) if (!taken[s]) fr.push_back(s);
        double tot = 0;
        for (int s : fr) {
            taken[s] = 1;
            if (p == n) tot += (s == n);
            else tot += go(p + 1);
            taken[s] = 0;
        }
        return tot / fr.size();
    };
    return go(1);
}
int main() {
    bool ok = true;
    if (fabs(Solution().nthPersonGetsNthSeat(1) - 1.0) > 1e-5) ok = false, cout << "FAIL 1227 ex1\n";
    if (fabs(Solution().nthPersonGetsNthSeat(2) - 0.5) > 1e-5) ok = false, cout << "FAIL 1227 ex2\n";
    for (int n = 1; n <= 8; n++)
        if (fabs(Solution().nthPersonGetsNthSeat(n) - brute(n)) > 1e-9) { ok = false; cout << "FAIL 1227 brute n=" << n << "\n"; }
    if (ok) cout << "OK 1227\n";
}
