// LC 3259 Maximum Energy Boost From Two Drinks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maxEnergyBoost(vector<int>& energyDrinkA, vector<int>& energyDrinkB) {
        int n = energyDrinkA.size();
        // a[i] / b[i] = best total over hours 0..i if we drink A / B in hour i
        vector<long long> a(n), b(n);
        a[0] = energyDrinkA[0]; b[0] = energyDrinkB[0];
        for (int i = 1; i < n; i++) {
            long long fromB = (i >= 2) ? b[i - 2] : 0;  // switching costs hour i-1
            long long fromA = (i >= 2) ? a[i - 2] : 0;
            a[i] = energyDrinkA[i] + max(a[i - 1], fromB);
            b[i] = energyDrinkB[i] + max(b[i - 1], fromA);
        }
        return max(a[n - 1], b[n - 1]);
    }
};
// ---- tests ----
long long brute(vector<int> &A, vector<int> &B) {   // each hour: A, B or rest; no direct switch
    int n = A.size(); long long best = 0; int tot = 1; for (int i = 0; i < n; i++) tot *= 3;
    for (int m = 0; m < tot; m++) {
        int x = m; vector<int> c(n); for (int i = 0; i < n; i++) { c[i] = x % 3; x /= 3; }
        bool okk = true; long long s = 0;
        for (int i = 0; i < n; i++) { if (c[i] == 1) s += A[i]; if (c[i] == 2) s += B[i]; if (i && c[i] && c[i - 1] && c[i] != c[i - 1]) okk = false; }
        if (okk) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,3,1}, b{3,1,1}; ok &= Solution().maxEnergyBoost(a, b) == 5; }
    { vector<int> a{4,1,1}, b{1,1,3}; ok &= Solution().maxEnergyBoost(a, b) == 7; }
    mt19937 rng(3259);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 3 + rng() % 5; vector<int> a(n), b(n); for (int i = 0; i < n; i++) { a[i] = 1 + rng() % 9; b[i] = 1 + rng() % 9; }
        if (Solution().maxEnergyBoost(a, b) != brute(a, b)) ok = false;
    }
    cout << (ok ? "OK 3259" : "FAIL 3259") << endl;
}
