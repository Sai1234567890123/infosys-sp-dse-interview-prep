// LC 3333 Find the Original Typed String II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int possibleStringCount(string word, int k) {
        const long long MOD = 1e9 + 7;
        vector<int> runs;                          // lengths of blocks of equal letters
        for (size_t i = 0; i < word.size();) {
            size_t j = i; while (j < word.size() && word[j] == word[i]) j++;
            runs.push_back(j - i); i = j;
        }
        long long total = 1;                       // each run keeps between 1 and len letters
        for (int r : runs) total = total * r % MOD;
        int m = runs.size();
        if (m >= k) return total;                  // every original already has length >= m >= k
        // count originals with length <= k-1: choose extra letters y_i in [0, len-1], sum y <= k-1-m
        int lim = k - 1 - m;
        vector<long long> dp(lim + 1, 0), nd(lim + 1);
        dp[0] = 1;
        for (int r : runs) {
            long long window = 0;                  // sliding sum of dp[s-r+1 .. s]
            for (int s = 0; s <= lim; s++) {
                window = (window + dp[s]) % MOD;
                if (s - r >= 0) window = (window - dp[s - r] + MOD) % MOD;
                nd[s] = window;
            }
            swap(dp, nd);
        }
        long long shortOnes = 0;
        for (long long x : dp) shortOnes = (shortOnes + x) % MOD;
        return (total - shortOnes + MOD) % MOD;   // complement: at least k = all - shorter than k
    }
};
// ---- tests ----
int brute(const string& w, int k) {
    vector<int> runs; for (size_t i = 0; i < w.size();) { size_t j = i; while (j < w.size() && w[j] == w[i]) j++; runs.push_back(j - i); i = j; }
    int cnt = 0;
    function<void(size_t, int)> go = [&](size_t i, int len) {
        if (i == runs.size()) { if (len >= k) cnt++; return; }
        for (int x = 1; x <= runs[i]; x++) go(i + 1, len + x);
    };
    go(0, 0);
    return cnt;
}
int main() {
    bool ok = true;
    if (Solution().possibleStringCount("aabbccdd", 7) != 5) ok = false;
    if (Solution().possibleStringCount("aabbccdd", 8) != 1) ok = false;
    if (Solution().possibleStringCount("aaabbb", 3) != 8) ok = false;
    mt19937 rng(61);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 12; string w; for (int i = 0; i < n; i++) w += char('a' + rng() % 2);
        int k = 1 + rng() % 14;
        if (brute(w, k) != Solution().possibleStringCount(w, k)) { ok = false; cout << "mismatch " << w << " " << k << "\n"; }
    }
    cout << (ok ? "OK 3333" : "FAIL 3333") << "\n";
}
