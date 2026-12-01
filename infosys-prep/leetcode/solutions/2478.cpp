// LC 2478 Number of Beautiful Partitions
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static bool prime(char c) { return c == '2' || c == '3' || c == '5' || c == '7'; }
public:
    int beautifulPartitions(string s, int k, int minLength) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        if (!prime(s[0]) || prime(s[n - 1])) return 0;
        // a cut position p (piece ends at p-1, next starts at p) is valid if s[p-1] non-prime and s[p] prime
        auto canCut = [&](int p) { return p == 0 || p == n || (!prime(s[p - 1]) && prime(s[p])); };
        // f[p] = ways to split s[0..p) into j pieces with p a valid boundary
        vector<long long> f(n + 1, 0), g(n + 1, 0);
        f[0] = 1;
        for (int j = 1; j <= k; j++) {
            fill(g.begin(), g.end(), 0);
            long long run = 0;                        // sum of f[q] for valid q <= p - minLength
            for (int p = 1; p <= n; p++) {
                int q = p - minLength;
                if (q >= 0 && canCut(q)) run = (run + f[q]) % MOD;
                if (canCut(p)) g[p] = run;
            }
            swap(f, g);
        }
        return f[n];
    }
};
// ---- tests ----
int brute(string s, int k, int mL) {
    int n = s.size(), cnt = 0;
    auto pr = [](char c) { return c == '2' || c == '3' || c == '5' || c == '7'; };
    for (int m = 0; m < (1 << (n - 1)); m++) {
        if (__builtin_popcount(m) != k - 1) continue;
        int st = 0; bool good = true;
        for (int i = 0; i < n; i++) if (i == n - 1 || (m >> i & 1)) {
            if (i - st + 1 < mL || !pr(s[st]) || pr(s[i])) good = false;
            st = i + 1;
        }
        cnt += good;
    }
    return cnt;
}
int main() {
    bool ok = true; Solution s;
    ok &= s.beautifulPartitions("23542185131", 3, 2) == 3;
    ok &= s.beautifulPartitions("23542185131", 3, 3) == 1;
    ok &= s.beautifulPartitions("3312958", 3, 1) == 1;
    mt19937 rng(7);
    for (int it = 0; it < 500; it++) {
        int n = rng() % 10 + 1; string t; for (int i = 0; i < n; i++) t += char('1' + rng() % 9);
        int k = rng() % n + 1, mL = rng() % n + 1;
        if (s.beautifulPartitions(t, k, mL) != brute(t, k, mL)) ok = false;
    }
    cout << (ok ? "OK 2478" : "FAIL 2478") << endl;
}
