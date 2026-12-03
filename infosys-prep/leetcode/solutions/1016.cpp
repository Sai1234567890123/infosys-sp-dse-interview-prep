// LC 1016 Binary String With Substrings Representing 1 To N
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool queryString(string s, int n) {
        // Collect every value in [1, n] that appears as a substring starting with '1'.
        // n < 2^30, so only substrings of length <= 30 matter.
        unordered_set<int> seen;
        int len = s.size();
        for (int i = 0; i < len; i++) {
            if (s[i] != '1') continue;                // skip leading zeros
            long long v = 0;
            for (int j = i; j < len && j - i < 31; j++) {
                v = v * 2 + (s[j] - '0');
                if (v > n) break;                     // longer substrings are even larger
                seen.insert((int)v);
            }
        }
        return (int)seen.size() == n;                 // all of 1..n found
    }
};
// ---- tests ----
bool brute(const string& s, int n) {
    for (int x = 1; x <= n; x++) {
        string b; for (int y = x; y; y >>= 1) b += char('0' + (y & 1));
        reverse(b.begin(), b.end());
        if (s.find(b) == string::npos) return false;
    }
    return true;
}
int main() {
    bool ok = true;
    vector<tuple<string, int, bool>> tests = {{"0110", 3, true}, {"0110", 4, false}, {"1", 1000000000, false}};
    for (auto& [s, n, exp] : tests) {
        bool got = Solution().queryString(s, n);
        if (got != exp) { ok = false; cout << "FAIL 1016 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(1016);
    for (int t = 0; t < 500 && ok; t++) {
        int L = rng() % 20 + 1, n = rng() % 12 + 1; string s(L, '0'); for (auto& c : s) c = '0' + rng() % 2;
        bool g = Solution().queryString(s, n), b = brute(s, n);
        if (g != b) { ok = false; cout << "FAIL 1016 random " << s << " " << n << "\n"; }
    }
    if (ok) cout << "OK 1016\n";
}
