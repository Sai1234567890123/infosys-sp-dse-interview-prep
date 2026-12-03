// LC 940 Distinct Subsequences II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int distinctSubseqII(string s) {
        const long long MOD = 1e9 + 7;
        long long endsWith[26] = {0};   // distinct non-empty subsequences ending with each letter
        for (char ch : s) {
            long long total = 0;
            for (int c = 0; c < 26; c++) total += endsWith[c];
            // every distinct subsequence (plus the empty one) extended by ch; this replaces the old
            // count for ch, because the old ones are all included again, so nothing is double counted
            endsWith[ch - 'a'] = (total + 1) % MOD;
        }
        long long ans = 0;
        for (int c = 0; c < 26; c++) ans += endsWith[c];
        return ans % MOD;
    }
};
// ---- tests ----
int brute(const string& s) {
    set<string> st; int n = s.size();
    for (int mask = 1; mask < (1 << n); mask++) { string t; for (int i = 0; i < n; i++) if (mask >> i & 1) t += s[i]; st.insert(t); }
    return st.size();
}
int main() {
    bool ok = true;
    ok &= Solution().distinctSubseqII("abc") == 7;
    ok &= Solution().distinctSubseqII("aba") == 6;
    ok &= Solution().distinctSubseqII("aaa") == 3;
    if (!ok) { cout << "FAIL 940 examples\n"; return 0; }
    mt19937 rng(47);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 12; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        if (Solution().distinctSubseqII(s) != brute(s)) { ok = false; break; }
    }
    cout << (ok ? "OK 940" : "FAIL 940 brute") << "\n";
}
