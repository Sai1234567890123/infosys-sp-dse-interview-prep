// LC 2982 Find Longest Special Substring That Occurs Thrice II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(string s) {
        // top[c] = the three longest runs of letter c (descending)
        vector<array<int, 3>> top(26, {0, 0, 0});
        int n = s.size();
        for (int i = 0; i < n;) {
            int j = i;
            while (j < n && s[j] == s[i]) j++;
            int len = j - i;
            auto& t = top[s[i] - 'a'];
            if (len > t[0]) { t[2] = t[1]; t[1] = t[0]; t[0] = len; }
            else if (len > t[1]) { t[2] = t[1]; t[1] = len; }
            else if (len > t[2]) t[2] = len;
            i = j;
        }
        int ans = 0;
        for (auto& t : top) {
            ans = max(ans, t[0] - 2);                // three copies inside the longest run
            ans = max(ans, min(t[0] - 1, t[1]));     // two in the longest run + one in the 2nd
            ans = max(ans, t[2]);                    // one in each of the top three runs
        }
        return ans > 0 ? ans : -1;
    }
};
// ---- tests ----
int brute(const string& s) {
    int n = s.size(), best = -1;
    for (char c = 'a'; c <= 'z'; c++) for (int L = 1; L <= n; L++) {
        string p(L, c); int cnt = 0;
        for (int i = 0; i + L <= n; i++) if (s.compare(i, L, p) == 0) cnt++;
        if (cnt >= 3) best = max(best, L);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<string, int>> tests = {{"aaaa", 2}, {"abcdef", -1}, {"abcaba", 1}};
    for (auto& [s, exp] : tests) {
        int got = Solution().maximumLength(s);
        if (got != exp) { ok = false; cout << "FAIL 2982 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(2982);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 15 + 3; string s(n, 'a'); for (auto& c : s) c = 'a' + rng() % 2;
        int g = Solution().maximumLength(s), b = brute(s);
        if (g != b) { ok = false; cout << "FAIL 2982 random " << s << " got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 2982\n";
}
