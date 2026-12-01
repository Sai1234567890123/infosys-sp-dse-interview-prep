// LC 1044 Longest Duplicate Substring
#include <bits/stdc++.h>
using namespace std;
class Solution {
    typedef unsigned long long ull;
    static const ull MOD = (1ULL << 61) - 1;
    static ull mul(ull a, ull b) { __uint128_t c = (__uint128_t)a * b; ull r = (ull)(c & MOD) + (ull)(c >> 61); return r >= MOD ? r - MOD : r; }
    vector<ull> h, pw;
    ull get(int i, int L) { return (h[i + L] + MOD - mul(h[i], pw[L])) % MOD; }   // hash of s[i..i+L)
    // start of a substring of length L that occurs twice, or -1
    int find(const string& s, int L) {
        unordered_map<ull, int> seen;
        seen.reserve(s.size() * 2);
        for (int i = 0; i + L <= (int)s.size(); i++) {
            ull v = get(i, L);
            auto it = seen.find(v);
            if (it != seen.end()) {
                if (s.compare(it->second, L, s, i, L) == 0) return i;   // confirm, so hash collisions cannot fool us
            } else seen[v] = i;
        }
        return -1;
    }
public:
    string longestDupSubstring(string s) {
        int n = s.size();
        ull base = 911382323ULL + (ull)chrono::steady_clock::now().time_since_epoch().count() % 1000003;
        h.assign(n + 1, 0); pw.assign(n + 1, 1);
        for (int i = 0; i < n; i++) { h[i + 1] = (mul(h[i], base) + s[i]) % MOD; pw[i + 1] = mul(pw[i], base); }
        int lo = 1, hi = n - 1, bestPos = -1, bestLen = 0;
        while (lo <= hi) {                      // if length L repeats, so does every shorter length
            int mid = (lo + hi) / 2, p = find(s, mid);
            if (p != -1) { bestPos = p; bestLen = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        return bestLen ? s.substr(bestPos, bestLen) : "";
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().longestDupSubstring("banana") == "ana";
    ok &= Solution().longestDupSubstring("abcd") == "";
    mt19937 rng(1044);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 2 + rng() % 12; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % 3);
        int e = 0;
        for (int L = 1; L < n; L++) { set<string> st; bool rep = false; for (int i = 0; i + L <= n; i++) if (!st.insert(s.substr(i, L)).second) rep = true; if (rep) e = L; }
        string g = Solution().longestDupSubstring(s);
        int occ = 0; for (int i = 0; i + (int)g.size() <= n && !g.empty(); i++) occ += s.compare(i, g.size(), g) == 0;
        if ((int)g.size() != e || (e > 0 && occ < 2)) { ok = false; cout << "FAIL 1044 brute " << s << "\n"; }
    }
    cout << (ok ? "OK 1044" : "FAIL 1044") << "\n";
}
