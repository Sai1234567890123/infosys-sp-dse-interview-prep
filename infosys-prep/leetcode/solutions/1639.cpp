// LC 1639 Number of Ways to Form a Target String Given a Dictionary
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numWays(vector<string>& words, string target) {
        const long long MOD = 1e9 + 7;
        int L = words[0].size(), t = target.size();
        vector<array<long long, 26>> cnt(L);         // cnt[j][c] = words having letter c in column j
        for (auto& a : cnt) a.fill(0);
        for (auto& w : words) for (int j = 0; j < L; j++) cnt[j][w[j] - 'a']++;
        // dp[i] = ways to build target[0..i-1] using the columns processed so far
        vector<long long> dp(t + 1, 0);
        dp[0] = 1;
        for (int j = 0; j < L; j++)                  // each column is used for at most one target letter
            for (int i = min(j + 1, t); i >= 1; i--) // go down so dp[i-1] is still "before column j"
                dp[i] = (dp[i] + dp[i - 1] * cnt[j][target[i - 1] - 'a']) % MOD;
        return dp[t];
    }
};
// ---- tests ----
long long brute(vector<string>& words, const string& target) {   // all increasing column tuples
    int L = words[0].size(), t = target.size(); long long total = 0;
    for (int mask = 0; mask < (1 << L); mask++) {
        if (__builtin_popcount(mask) != t) continue;
        long long ways = 1; int i = 0;
        for (int j = 0; j < L; j++) if (mask >> j & 1) {
            int c = 0; for (auto& w : words) c += w[j] == target[i];
            ways *= c; i++;
        }
        total += ways;
    }
    return total;
}
int main() {
    bool ok = true;
    { vector<string> w{"acca","bbbb","caca"}; ok &= Solution().numWays(w, "aba") == 6; }
    { vector<string> w{"abba","baab"}; ok &= Solution().numWays(w, "bab") == 4; }
    if (!ok) { cout << "FAIL 1639 examples\n"; return 0; }
    mt19937 rng(101);
    for (int it = 0; it < 400; it++) {
        int k = 1 + rng() % 4, L = 1 + rng() % 8, t = 1 + rng() % 4;
        vector<string> w(k, string(L, 'a')); for (auto& s : w) for (auto& c : s) c = 'a' + rng() % 3;
        string tg(t, 'a'); for (auto& c : tg) c = 'a' + rng() % 3;
        if (Solution().numWays(w, tg) != brute(w, tg)) { cout << "FAIL 1639 brute\n"; return 0; }
    }
    cout << "OK 1639\n";
}
