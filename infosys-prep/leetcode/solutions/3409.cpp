// LC 3409 Longest Subsequence With Decreasing Adjacent Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        const int V = 301, D = 300;            // values 1..300, differences 0..299
        // f[v][d] = longest valid subsequence ending with value v whose last difference is >= d
        vector<vector<int>> f(V, vector<int>(D + 1, 0));
        int ans = 1;
        vector<int> exact(D + 1);
        for (int x : nums) {
            // exact[d] = best length ending at x with last difference exactly d
            for (int d = 0; d < D; d++) {
                int best = 0;
                if (x - d >= 1) best = max(best, f[x - d][d]);
                if (x + d < V) best = max(best, f[x + d][d]);
                exact[d] = best + 1;           // best = 0 means start fresh (length 1)
            }
            int suffix = 1;
            for (int d = D - 1; d >= 0; d--) { // suffix max turns "exactly d" into ">= d"
                suffix = max(suffix, exact[d]);
                f[x][d] = max(f[x][d], suffix);
                ans = max(ans, f[x][d]);
            }
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {
    int n = a.size(), best = 1;
    for (int mask = 1; mask < (1 << n); mask++) {
        vector<int> s; for (int i = 0; i < n; i++) if (mask >> i & 1) s.push_back(a[i]);
        bool okk = true;
        for (size_t i = 2; i < s.size(); i++) if (abs(s[i] - s[i-1]) > abs(s[i-1] - s[i-2])) okk = false;
        if (okk) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tests = {{{16,6,3}, 3}, {{6,5,3,4,2,1}, 4}, {{10,20,10,19,10,20}, 5}};
    for (auto& [a, exp] : tests) {
        int got = Solution().longestSubsequence(a);
        if (got != exp) { ok = false; cout << "FAIL 3409 got " << got << " exp " << exp << "\n"; }
    }
    mt19937 rng(3409);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 11 + 2; vector<int> a(n);
        int hi = (t % 2) ? 300 : 8;
        for (auto& x : a) x = rng() % hi + 1;
        int g = Solution().longestSubsequence(a), b = brute(a);
        if (g != b) { ok = false; cout << "FAIL 3409 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3409\n";
}
