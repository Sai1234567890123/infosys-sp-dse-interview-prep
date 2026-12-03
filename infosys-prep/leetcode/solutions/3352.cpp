// LC 3352 Count K-Reducible Numbers Less Than N
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countKReducibleNumbers(string s, int k) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        // steps[c] = operations to bring c down to 1 (popcount repeatedly); c <= 800
        vector<int> steps(n + 1, 0);
        for (int c = 2; c <= n; c++) steps[c] = 1 + steps[__builtin_popcount(c)];
        vector<vector<long long>> C(n + 1, vector<long long>(n + 1, 0));
        for (int i = 0; i <= n; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD; }
        // cntBits[c] = how many x in [1, n) have popcount c (digit-by-digit: put a 0 where s has a 1)
        vector<long long> cntBits(n + 1, 0);
        int ones = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] != '1') continue;
            int rest = n - 1 - i;     // free bits after position i
            for (int c = ones; c <= ones + rest; c++) cntBits[c] = (cntBits[c] + C[rest][c - ones]) % MOD;
            ones++;
        }
        // x is k-reducible if x's first step gives c and c needs at most k-1 more steps
        long long ans = 0;
        for (int c = 1; c <= n; c++) if (steps[c] <= k - 1) ans = (ans + cntBits[c]) % MOD;
        return ans;
    }
};
// ---- tests ----
long long brute(const string& s, int k) {
    long long n = stoll(s, nullptr, 2), c = 0;
    for (long long x = 1; x < n; x++) {
        long long y = x; int ops = 0; while (y != 1) { y = __builtin_popcountll(y); ops++; }
        c += ops <= k;
    }
    return c;
}
int main() {
    bool ok = true;
    if (Solution().countKReducibleNumbers("111", 1) != 3) { ok = false; cout << "FAIL 3352 ex1\n"; }
    if (Solution().countKReducibleNumbers("1000", 2) != 6) { ok = false; cout << "FAIL 3352 ex2\n"; }
    if (Solution().countKReducibleNumbers("1", 3) != 0) { ok = false; cout << "FAIL 3352 ex3\n"; }
    mt19937 rng(27);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 14 + 1; string s = "1"; for (int i = 1; i < n; i++) s += char('0' + rng() % 2);
        int k = rng() % 5 + 1;
        if (brute(s, k) != Solution().countKReducibleNumbers(s, k)) { ok = false; cout << "FAIL 3352 brute " << s << " " << k << "\n"; }
    }
    if (ok) cout << "OK 3352\n";
}
