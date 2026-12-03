// LC 754 Reach a Number
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int reachNumber(int target) {
        long long t = llabs((long long)target);   // the line is symmetric
        long long k = 0, sum = 0;
        // need sum >= t, and the surplus sum - t must be even:
        // flipping step j from +j to -j lowers the sum by 2j, so any even surplus <= sum can be removed
        while (sum < t || (sum - t) % 2 != 0) {
            k++;
            sum += k;
        }
        return (int)k;
    }
};
// ---- tests ----
int brute(int target) {   // exact reachable sets move by move
    set<int> cur{0};
    for (int k = 1;; k++) {
        set<int> nx;
        for (int p : cur) { nx.insert(p + k); nx.insert(p - k); }
        cur = nx;
        if (cur.count(target)) return k;
    }
}
int main() {
    bool ok = true;
    ok &= Solution().reachNumber(2) == 3;
    ok &= Solution().reachNumber(3) == 2;
    for (int t = -60; t <= 60 && ok; t++) {
        if (t == 0) continue;
        if (Solution().reachNumber(t) != brute(t)) { ok = false; cout << "FAIL 754 brute " << t << "\n"; }
    }
    ok &= Solution().reachNumber(-1000000000) == Solution().reachNumber(1000000000);
    cout << (ok ? "OK 754" : "FAIL 754") << "\n";
}
