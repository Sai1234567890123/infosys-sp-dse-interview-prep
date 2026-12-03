// LC 3316 Find Maximum Removals From Source String
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxRemovals(string source, string pattern, vector<int>& targetIndices) {
        int n = source.size(), m = pattern.size();
        vector<int> removable(n, 0);
        for (int idx : targetIndices) removable[idx] = 1;
        // dp[j] = max removals so far while pattern[0..j) is matched by the kept characters
        const int NEG = INT_MIN / 2;
        vector<int> dp(m + 1, NEG);
        dp[0] = 0;
        for (int i = 0; i < n; i++) {
            // go j downward so dp[j-1] is still the value before source[i]
            for (int j = m; j >= 0; j--) {
                int best = dp[j] + removable[i];               // source[i] not used for the pattern: remove it if allowed
                if (j > 0 && source[i] == pattern[j - 1])
                    best = max(best, dp[j - 1]);               // use source[i] as pattern[j-1] (must keep it)
                dp[j] = best;
            }
        }
        return dp[m];
    }
};
// ---- tests ----
int brute(string& src, string& pat, vector<int>& tg) { // try every subset of removable indices
    int t = tg.size(), best = 0;
    for (int mask = 0; mask < (1 << t); mask++) {
        vector<bool> rem(src.size(), false); for (int i = 0; i < t; i++) if (mask >> i & 1) rem[tg[i]] = true;
        size_t j = 0; for (size_t i = 0; i < src.size() && j < pat.size(); i++) if (!rem[i] && src[i] == pat[j]) j++;
        if (j == pat.size()) best = max(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    vector<string> S = {"abbaa", "bcda", "dda", "yeyeykyded"}, P = {"aba", "d", "dda", "yeyyd"};
    vector<vector<int>> T = {{0,1,2},{0,3},{0,1,2},{0,2,3,4}}; vector<int> out = {1, 2, 0, 2};
    for (int i = 0; i < 4; i++) if (Solution().maxRemovals(S[i], P[i], T[i]) != out[i]) { ok = false; cout << "FAIL 3316 ex" << i + 1 << "\n"; }
    mt19937 rng(32);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        string p; for (int i = 0; i < n; i++) if (rng() % 3 == 0) p += s[i]; if (p.empty()) p = s.substr(rng() % n, 1);
        vector<int> tg; for (int i = 0; i < n; i++) if (rng() % 2) tg.push_back(i); if (tg.empty()) tg.push_back(rng() % n);
        if (Solution().maxRemovals(s, p, tg) != brute(s, p, tg)) { ok = false; cout << "FAIL 3316 brute\n"; }
    }
    if (ok) cout << "OK 3316\n";
}
