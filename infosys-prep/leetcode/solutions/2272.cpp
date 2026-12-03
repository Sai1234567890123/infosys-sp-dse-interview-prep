// LC 2272 Substring With Largest Variance
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int largestVariance(string s) {
        int total[26] = {0};
        for (char c : s) total[c - 'a']++;
        int ans = 0;
        for (int a = 0; a < 26; a++)             // a = the frequent letter (+1)
            for (int b = 0; b < 26; b++) {       // b = the rare letter (-1)
                if (a == b || !total[a] || !total[b]) continue;
                int ca = 0, cb = 0, restB = total[b];
                for (char ch : s) {
                    int c = ch - 'a';
                    if (c == a) ca++;
                    if (c == b) { cb++; restB--; }
                    if (cb > 0) ans = max(ans, ca - cb);   // need at least one b in the window
                    // Kadane reset, but only if a later b exists to put back in the window
                    if (ca < cb && restB > 0) { ca = 0; cb = 0; }
                }
            }
        return ans;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = 0;
    for (int i = 0; i < n; i++) {
        int cnt[26] = {0};
        for (int j = i; j < n; j++) {
            cnt[s[j] - 'a']++;
            int mx = 0, mn = INT_MAX;
            for (int c = 0; c < 26; c++) if (cnt[c]) { mx = max(mx, cnt[c]); mn = min(mn, cnt[c]); }
            best = max(best, mx - mn);
        }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<string, int>> tests = {{"aababbb", 3}, {"abcde", 0}};
    for (auto& [s, exp] : tests) {
        int got = Solution().largestVariance(s);
        if (got != exp) { ok = false; cout << "FAIL 2272 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(2272);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 14 + 1; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 3;
        int g = Solution().largestVariance(s), b = brute(s);
        if (g != b) { ok = false; cout << "FAIL 2272 random " << s << " got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 2272\n";
}
