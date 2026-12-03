// LC 3261 Count Substrings That Satisfy K-Constraint II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> countKConstraintSubstrings(string s, int k, vector<vector<int>>& queries) {
        int n = s.size();
        // lft[j] = smallest start so that s[lft[j]..j] is valid (zeros <= k or ones <= k).
        // Validity is closed under shrinking, so every start in [lft[j], j] works, and lft is non-decreasing.
        vector<int> lft(n);
        int cnt[2] = {0, 0}, l = 0;
        for (int j = 0; j < n; j++) {
            cnt[s[j] - '0']++;
            while (cnt[0] > k && cnt[1] > k) cnt[s[l++] - '0']--;
            lft[j] = l;
        }
        // pre[j+1] = sum over ends 0..j of (j - lft[j] + 1)
        vector<long long> pre(n + 1, 0);
        for (int j = 0; j < n; j++) pre[j + 1] = pre[j] + (j - lft[j] + 1);
        vector<long long> res;
        for (auto& q : queries) {
            int L = q[0], R = q[1];
            // first end p in [L, R] whose own window starts at or after L (lft is sorted, so binary search)
            int p = lower_bound(lft.begin() + L, lft.begin() + R + 1, L) - lft.begin();
            // ends L..p-1: every start from L works -> 1 + 2 + ... + (p - L)
            long long m = p - L;
            long long ans = m * (m + 1) / 2;
            // ends p..R: the window is already inside [L, R], use the prefix sums
            ans += pre[R + 1] - pre[p];
            res.push_back(ans);
        }
        return res;
    }
};
// ---- tests ----
vector<long long> brute(string& s, int k, vector<vector<int>>& qs) {
    vector<long long> r;
    for (auto& q : qs) {
        long long c = 0;
        for (int i = q[0]; i <= q[1]; i++) { int z = 0, o = 0; for (int j = i; j <= q[1]; j++) { (s[j] == '0' ? z : o)++; if (z <= k || o <= k) c++; } }
        r.push_back(c);
    }
    return r;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> q = {{0,6}}; if (Solution().countKConstraintSubstrings("0001111", 2, q) != vector<long long>{26}) { ok = false; cout << "FAIL 3261 ex1\n"; }
    }
    {
        vector<vector<int>> q = {{0,5},{1,4},{2,3}}; if (Solution().countKConstraintSubstrings("010101", 1, q) != vector<long long>{15,9,3}) { ok = false; cout << "FAIL 3261 ex2\n"; }
    }
    mt19937 rng(28);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 14 + 1, k = rng() % n + 1; string s(n, '0'); for (auto& c : s) c = '0' + rng() % 2;
        vector<vector<int>> qs; for (int i = 0; i < 6; i++) { int a = rng() % n, b = rng() % n; if (a > b) swap(a, b); qs.push_back({a, b}); }
        if (Solution().countKConstraintSubstrings(s, k, qs) != brute(s, k, qs)) { ok = false; cout << "FAIL 3261 brute\n"; }
    }
    if (ok) cout << "OK 3261\n";
}
