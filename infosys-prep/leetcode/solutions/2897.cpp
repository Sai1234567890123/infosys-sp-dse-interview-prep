// LC 2897 Apply Operations on Array to Maximize Sum of Squares
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        // (a, b) -> (a AND b, a OR b) never changes how many numbers have each bit set,
        // and it can move bits freely between numbers. So we just count each bit...
        int cnt[31] = {0};
        for (int x : nums) for (int b = 0; b < 31; b++) cnt[b] += x >> b & 1;
        // ...and build the k numbers greedily: each new number takes every bit still available.
        // Making one number as large as possible is best because squares reward concentration.
        long long ans = 0;
        for (int t = 0; t < k; t++) {
            long long v = 0;
            for (int b = 0; b < 31; b++) if (cnt[b] > 0) { v |= 1LL << b; cnt[b]--; }
            ans = (ans + v % MOD * (v % MOD)) % MOD;
        }
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int> a, int k) { // explore every array reachable by the operation (tiny inputs)
    set<vector<int>> seen; queue<vector<int>> q; sort(a.begin(), a.end()); seen.insert(a); q.push(a); long long best = 0;
    while (!q.empty()) {
        auto v = q.front(); q.pop();
        auto w = v; sort(w.rbegin(), w.rend()); long long s = 0; for (int i = 0; i < k; i++) s += 1LL * w[i] * w[i]; best = max(best, s);
        for (size_t i = 0; i < v.size(); i++) for (size_t j = i + 1; j < v.size(); j++) {
            auto u = v; u[i] = v[i] & v[j]; u[j] = v[i] | v[j]; sort(u.begin(), u.end());
            if (seen.insert(u).second) q.push(u);
        }
    }
    return best % 1000000007;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {2,6,5,8}; if (Solution().maxSum(a, 2) != 261) { ok = false; cout << "FAIL 2897 ex1\n"; }
    }
    {
        vector<int> a = {4,5,4,7}; if (Solution().maxSum(a, 3) != 90) { ok = false; cout << "FAIL 2897 ex2\n"; }
    }
    mt19937 rng(36);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 5 + 1, k = rng() % n + 1; vector<int> a(n); for (auto& x : a) x = rng() % 16 + 1;
        if (Solution().maxSum(a, k) != brute(a, k)) { ok = false; cout << "FAIL 2897 brute\n"; }
    }
    if (ok) cout << "OK 2897\n";
}
