// LC 1520 Maximum Number of Non-Overlapping Substrings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<string> maxNumOfSubstrings(string s) {
        int n = s.size();
        vector<int> L(26, n), R(26, -1);
        for (int i = 0; i < n; i++) { L[s[i] - 'a'] = min(L[s[i] - 'a'], i); R[s[i] - 'a'] = i; }
        // smallest valid substring that starts at first occurrence i of its letter, or -1 if impossible
        auto extend = [&](int i) {
            int r = R[s[i] - 'a'];
            for (int j = i; j <= r; j++) {
                int c = s[j] - 'a';
                if (L[c] < i) return -1;   // a letter inside also appears before i: cannot start here
                r = max(r, R[c]);          // must include every occurrence of each letter inside
            }
            return r;
        };
        vector<string> res;
        int lastEnd = -1;
        for (int i = 0; i < n; i++) {
            if (i != L[s[i] - 'a']) continue;
            int r = extend(i);
            if (r == -1) continue;
            // valid substrings are nested or disjoint. If this one starts inside the last chosen one,
            // it lies inside it, so replacing keeps the count and shortens the total length
            if (i > lastEnd) res.push_back("");
            res.back() = s.substr(i, r - i + 1);
            lastEnd = r;
        }
        return res;
    }
};
// ---- tests ----
vector<string> brute(const string& s) {
    int n = s.size();
    vector<vector<bool>> valid(n, vector<bool>(n, false));
    for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
        bool g = true;
        for (int k = 0; k < n && g; k++) if (k < i || k > j) for (int t = i; t <= j; t++) if (s[t] == s[k]) { g = false; break; }
        valid[i][j] = g;
    }
    // dp from the right: best (count, -length) and choice
    vector<pair<int,int>> dp(n + 1, {0, 0}); vector<int> ch(n + 1, -1);
    for (int i = n - 1; i >= 0; i--) {
        dp[i] = dp[i + 1]; ch[i] = -1;
        for (int j = i; j < n; j++) if (valid[i][j]) {
            pair<int,int> c{dp[j + 1].first + 1, dp[j + 1].second - (j - i + 1)};
            if (c > dp[i]) { dp[i] = c; ch[i] = j; }
        }
    }
    vector<string> r; for (int i = 0; i < n; ) { if (ch[i] == -1) i++; else { r.push_back(s.substr(i, ch[i] - i + 1)); i = ch[i] + 1; } }
    return r;
}
int main() {
    bool ok = true;
    auto srt = [](vector<string> v) { sort(v.begin(), v.end()); return v; };
    ok &= srt(Solution().maxNumOfSubstrings("adefaddaccc")) == srt({"e","f","ccc"});
    ok &= srt(Solution().maxNumOfSubstrings("abbaccd")) == srt({"d","bb","cc"});
    if (!ok) { cout << "FAIL 1520 examples\n"; return 0; }
    mt19937 rng(107);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 10; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 4;
        if (srt(Solution().maxNumOfSubstrings(s)) != srt(brute(s))) { ok = false; break; }
    }
    cout << (ok ? "OK 1520" : "FAIL 1520 brute") << "\n";
}
