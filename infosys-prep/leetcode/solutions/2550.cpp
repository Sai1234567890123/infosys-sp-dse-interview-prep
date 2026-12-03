// LC 2550 Count Collisions of Monkeys on a Polygon
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int monkeyMove(int n) {
        const long long MOD = 1e9 + 7;
        long long r = 1, b = 2, e = n;
        while (e > 0) {                       // r = 2^n mod p
            if (e & 1) r = r * b % MOD;
            b = b * b % MOD;
            e >>= 1;
        }
        // only "all clockwise" and "all counter-clockwise" avoid collisions
        return (int)((r - 2 + MOD) % MOD);
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().monkeyMove(3) == 6;
    ok &= Solution().monkeyMove(4) == 14;
    if (!ok) { cout << "FAIL 2550 examples\n"; return 0; }
    for (int n = 3; n <= 14; n++) {          // enumerate every move choice
        int cnt = 0;
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<int> to(n); for (int i = 0; i < n; i++) to[i] = (mask >> i & 1) ? (i + 1) % n : (i + n - 1) % n;
            bool col = false; vector<int> seen(n, 0);
            for (int i = 0; i < n; i++) { if (seen[to[i]]++) col = true; if (to[to[i]] == i) col = true; }
            cnt += col;
        }
        if (Solution().monkeyMove(n) != cnt) { cout << "FAIL 2550 brute\n"; return 0; }
    }
    cout << "OK 2550\n";
}
