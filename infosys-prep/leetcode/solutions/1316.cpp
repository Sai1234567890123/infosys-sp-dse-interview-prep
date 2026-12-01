// LC 1316 Distinct Echo Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int distinctEchoSubstrings(string text) {
        int n = text.size();
        // lcp[i][j] = length of the longest common prefix of text[i..] and text[j..]
        vector<vector<short>> lcp(n + 1, vector<short>(n + 1, 0));
        for (int i = n - 1; i >= 0; i--)
            for (int j = n - 1; j > i; j--)
                if (text[i] == text[j]) lcp[i][j] = lcp[i + 1][j + 1] + 1;
        // polynomial hash (mod 2^61-1) of prefixes, to tell distinct substrings apart
        const unsigned long long MOD = (1ULL << 61) - 1, B = 131;
        auto mul = [&](unsigned long long a, unsigned long long b) { return (unsigned long long)((__uint128_t)a * b % MOD); };
        vector<unsigned long long> h(n + 1, 0), pw(n + 1, 1);
        for (int i = 0; i < n; i++) { h[i + 1] = (mul(h[i], B) + text[i]) % MOD; pw[i + 1] = mul(pw[i], B); }
        int count = 0;
        for (int len = 1; 2 * len <= n; len++) {          // half length
            unordered_set<unsigned long long> seen;         // distinct halves for this length
            for (int i = 0; i + 2 * len <= n; i++)
                if (lcp[i][i + len] >= len) {               // text[i..i+len) == text[i+len..i+2len)
                    unsigned long long hv = (h[i + len] + MOD - mul(h[i], pw[len])) % MOD;
                    if (seen.insert(hv).second) count++;
                }
        }
        return count;
    }
};
// ---- tests ----
int brute(const string &t) {
    set<string> s; int n = t.size();
    for (int i = 0; i < n; i++) for (int L = 1; i + 2 * L <= n; L++) if (t.substr(i, L) == t.substr(i + L, L)) s.insert(t.substr(i, 2 * L));
    return s.size();
}
int main() {
    bool ok = true;
    ok &= Solution().distinctEchoSubstrings("abcabcabc") == 3;
    ok &= Solution().distinctEchoSubstrings("leetcodeleetcode") == 2;
    mt19937 rng(1316);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 20; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 2);
        if (Solution().distinctEchoSubstrings(s) != brute(s)) { ok = false; cout << "FAIL 1316 brute\n"; }
    }
    string big(2000, 'a'); ok &= Solution().distinctEchoSubstrings(big) == 1000;
    cout << (ok ? "OK 1316" : "FAIL 1316") << "\n";
}
