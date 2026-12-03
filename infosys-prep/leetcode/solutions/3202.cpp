// LC 3202 Find the Maximum Length of Valid Subsequence II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumLength(vector<int>& nums, int k) {
        // dp[a][b] = longest valid subsequence whose last element has residue b and the one before it residue a.
        // Valid means every adjacent pair has the same (x + y) % k, which forces residues to alternate a, b, a, b...
        vector<vector<int>> dp(k, vector<int>(k, 0));
        int best = 0;
        for (int x : nums) {
            int b = x % k;
            for (int a = 0; a < k; a++) {
                dp[a][b] = max(dp[a][b], dp[b][a] + 1);   // extend a sequence ending ..., b, a with this b
                best = max(best, dp[a][b]);
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& a, int k) {
    int n = a.size(), best = 0;
    for (int m = 1; m < (1 << n); m++) {
        vector<int> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(a[i]);
        bool good = true;
        for (size_t i = 2; i < s.size(); i++) if ((s[i - 1] + s[i]) % k != (s[0] + s[1]) % k) good = false;
        if (good) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int exp) {
        int got = Solution().maximumLength(a, k);
        if (got != exp) { ok = false; cout << "FAIL 3202 got " << got << " exp " << exp << "\n"; }
    };
    chk({1,2,3,4,5}, 2, 5); chk({1,4,2,3,1,4}, 3, 4);
    mt19937 rng(73);
    for (int it = 0; it < 400; it++) {
        int n = 2 + rng() % 11, k = 1 + rng() % 5; vector<int> a(n);
        for (auto& x : a) x = 1 + rng() % 20;
        chk(a, k, brute(a, k));
    }
    cout << (ok ? "OK 3202" : "FAIL 3202") << "\n";
}
