// LC 903 Valid Permutations for DI Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numPermsDISequence(string s) {
        const int MOD = 1e9 + 7;
        int n = s.size();
        // dp[j] = ways to arrange the first i+1 numbers (relative order only)
        //         so that the last one is the j-th smallest among them (j = 0..i)
        vector<long long> dp(1, 1);
        for (int i = 1; i <= n; i++) {
            vector<long long> pre(i + 1, 0);           // prefix sums of the old dp
            for (int j = 0; j < i; j++) pre[j + 1] = (pre[j] + dp[j]) % MOD;
            vector<long long> nd(i + 1, 0);
            for (int j = 0; j <= i; j++) {
                // the new last element has rank j; earlier elements with rank >= j shift up by one
                if (s[i - 1] == 'I') nd[j] = pre[j];                         // previous rank k < j
                else nd[j] = (pre[i] - pre[j] + MOD) % MOD;                  // previous rank k >= j
            }
            dp = nd;
        }
        long long ans = 0;
        for (long long v : dp) ans = (ans + v) % MOD;
        return ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(); vector<int> p(n + 1); iota(p.begin(), p.end(), 0); int c = 0;
    do { bool g = true; for (int i = 0; i < n && g; i++) g = (s[i] == 'I') ? p[i] < p[i + 1] : p[i] > p[i + 1]; c += g; } while (next_permutation(p.begin(), p.end()));
    return c;
}
int main() {
    bool ok = true;
    if (Solution().numPermsDISequence("DID") != 5) { ok = false; cout << "FAIL 903 ex1\n"; }
    if (Solution().numPermsDISequence("D") != 1) { ok = false; cout << "FAIL 903 ex2\n"; }
    mt19937 rng(903);
    for (int it = 0; it < 300 && ok; it++) {
        int n = rng() % 8 + 1; string s; for (int i = 0; i < n; i++) s += rng() % 2 ? 'I' : 'D';
        if (Solution().numPermsDISequence(s) != brute(s)) { ok = false; cout << "FAIL 903 brute " << s << "\n"; }
    }
    if (ok) cout << "OK 903\n";
}
