// LC 1830 Minimum Number of Operations to Make String Sorted
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static const long long MOD = 1e9 + 7;
    static long long pw(long long b, long long e) { long long r = 1; b %= MOD; while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
public:
    int makeStringSorted(string s) {
        // each operation turns s into its previous permutation, so the answer is
        // the number of distinct permutations smaller than s (its rank)
        int n = s.size();
        vector<long long> fact(n + 1, 1), inv(n + 1, 1);
        for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
        inv[n] = pw(fact[n], MOD - 2);
        for (int i = n; i > 0; i--) inv[i - 1] = inv[i] * i % MOD;
        int cnt[26] = {};
        long long ans = 0;
        for (int i = n - 1; i >= 0; i--) {             // build suffix counts from the right
            cnt[s[i] - 'a']++;
            long long smaller = 0;
            for (int c = 0; c < s[i] - 'a'; c++) smaller += cnt[c];
            // put a smaller letter c at i and arrange the rest freely:
            // sum over c < s[i] of (n-i-1)! / (prod cnt! with cnt[c] lowered by 1)
            //   = (#smaller letters in suffix) * (n-i-1)! / prod cnt!
            long long ways = smaller * fact[n - i - 1] % MOD;
            for (int c = 0; c < 26; c++) ways = ways * inv[cnt[c]] % MOD;  // divide by duplicate orders
            ans = (ans + ways) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(string s) {   // count distinct permutations smaller than s
    string t = s; sort(t.begin(), t.end()); long long r = 0;
    do { if (t < s) r++; } while (next_permutation(t.begin(), t.end()));
    return r;
}
int main() {
    bool ok = true; Solution s;
    ok &= s.makeStringSorted("cba") == 5; ok &= s.makeStringSorted("aabaa") == 2;
    mt19937 rng(20);
    for (int it = 0; it < 400; it++) {
        int n = rng() % 8 + 1; string t; for (int i = 0; i < n; i++) t += char('a' + rng() % 3);
        if (s.makeStringSorted(t) != brute(t)) ok = false;
    }
    cout << (ok ? "OK 1830" : "FAIL 1830") << endl;
}
