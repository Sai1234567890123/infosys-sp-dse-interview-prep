// LC 3458 Select K Disjoint Special Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool maxSubstringLength(string s, int k) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            if (first[c] == -1) first[c] = i;
            last[c] = i;
        }
        // A special substring must start at the first occurrence of its first letter.
        // For each letter, build the smallest closed interval starting there.
        vector<pair<int,int>> cand;                      // (end, start)
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1) continue;
            int st = first[c], en = last[c];
            bool okIv = true;
            for (int j = st; j <= en; j++) {
                int d = s[j] - 'a';
                if (first[d] < st) { okIv = false; break; }   // letter also appears before the interval
                en = max(en, last[d]);                         // must include all copies of d
            }
            if (okIv && !(st == 0 && en == n - 1)) cand.push_back({en, st});   // whole string is not allowed
        }
        // interval scheduling: most disjoint intervals = greedily take the one ending earliest
        sort(cand.begin(), cand.end());
        int cnt = 0, lastEnd = -1;
        for (auto [en, st] : cand)
            if (st > lastEnd) { cnt++; lastEnd = en; }
        return cnt >= k;
    }
};
// ---- tests ----
// brute: every special substring, then dp for the most disjoint ones
int bruteMax(const string& s) {
    int n = s.size();
    vector<vector<char>> sp(n, vector<char>(n, 0));
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        if (i == 0 && j == n - 1) continue;
        bool good = true;
        for (int t = i; t <= j && good; t++) for (int u = 0; u < n; u++) if ((u < i || u > j) && s[u] == s[t]) { good = false; break; }
        sp[i][j] = good;
    }
    vector<int> f(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) { f[i] = f[i + 1]; for (int j = i; j < n; j++) if (sp[i][j]) f[i] = max(f[i], 1 + f[j + 1]); }
    return f[0];
}
int main() {
    bool ok = true;
    auto check = [&](string s, int k, bool exp, const char* name) {
        bool r = Solution().maxSubstringLength(s, k); if (r != exp) { ok = false; cout << name << " got " << r << " for " << s << " k=" << k << "\n"; }
    };
    check("abcdbaefab", 2, true, "ex1");
    check("cdefdc", 3, false, "ex2");
    check("abeabe", 0, true, "ex3");
    mt19937 rng(3458);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 10, A = 1 + rng() % 5; string s; for (int i = 0; i < n; i++) s += char('a' + rng() % A);
        int mx = bruteMax(s);
        for (int k = 0; k <= 6; k++) check(s, k, mx >= k, "brute");
    }
    cout << (ok ? "OK 3458" : "FAIL 3458") << "\n";
}
