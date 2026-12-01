// LC 1712 Ways to Split Array Into Three Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int waysToSplit(vector<int>& nums) {
        const int MOD = 1e9 + 7;
        int n = nums.size();
        vector<int> pre(n + 1, 0);   // pre[i] = sum of first i elements
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        long long ans = 0;
        // left = nums[0..i-1] (i elements), mid = nums[i..j-1], right = nums[j..n-1]
        for (int i = 1, lo = 2, hi = 2; i <= n - 2; i++) {
            int left = pre[i];
            if (3LL * left > pre[n]) break;                     // left too big, will only grow
            lo = max(lo, i + 1);
            while (lo < n && pre[lo] - left < left) lo++;      // smallest j with mid >= left
            hi = max(hi, lo);
            while (hi < n && pre[n] - pre[hi] >= pre[hi] - left) hi++;   // first j with right < mid
            if (lo < hi) ans += hi - lo;                       // valid j in [lo, hi)
        }
        return ans % MOD;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    for (int i = 1; i < n; i++) for (int j = i + 1; j < n; j++) {
        long long L = 0, M = 0, R = 0;
        for (int x = 0; x < n; x++) (x < i ? L : x < j ? M : R) += a[x];
        c += (L <= M && M <= R);
    }
    return c;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>, int>> tc = {{{1,1,1},1},{{1,2,2,2,5,0},3},{{3,2,1},0}};
    for (auto& [a, e] : tc) if (Solution().waysToSplit(a) != e) { ok = false; cout << "FAIL 1712 ex\n"; }
    mt19937 rng(24);
    for (int t = 0; t < 500; t++) {
        int n = rng() % 10 + 3; vector<int> a(n); for (auto& x : a) x = rng() % 4;
        if (Solution().waysToSplit(a) != brute(a)) { ok = false; cout << "FAIL 1712 brute\n"; break; }
    }
    if (ok) cout << "OK 1712\n";
}
