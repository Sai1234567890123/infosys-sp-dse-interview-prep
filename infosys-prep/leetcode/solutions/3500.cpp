// LC 3500 Minimum Cost to Divide Array Into Subarrays
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> pn(n + 1, 0), pc(n + 1, 0);
        for (int i = 0; i < n; i++) { pn[i + 1] = pn[i] + nums[i]; pc[i + 1] = pc[i] + cost[i]; }
        // sum of k*i*C(i-th part) = k * sum over parts of (cost of the whole suffix from that part's start),
        // so a part [l..r] can be charged pn[r+1]*(pc[r+1]-pc[l]) + k*(pc[n]-pc[l]) without knowing i.
        vector<long long> dp(n + 1, LLONG_MAX);   // dp[l] = min cost to divide nums[l..n-1]
        dp[n] = 0;
        for (int l = n - 1; l >= 0; l--)
            for (int r = l; r < n; r++)
                dp[l] = min(dp[l], dp[r + 1] + pn[r + 1] * (pc[r + 1] - pc[l]) + k * (pc[n] - pc[l]));
        return dp[0];
    }
};
// ---- tests ----
long long brute(const vector<int>& a, const vector<int>& c, int k) {
    int n = a.size(); long long best = LLONG_MAX;
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {   // bit i set = cut after index i
        long long tot = 0, i = 1; int l = 0;
        for (int r = 0; r < n; r++) if (r == n - 1 || (mask >> r & 1)) {
            long long sn = 0, sc = 0;
            for (int t = 0; t <= r; t++) sn += a[t];
            for (int t = l; t <= r; t++) sc += c[t];
            tot += (sn + k * i) * sc; i++; l = r + 1;
        }
        best = min(best, tot);
    }
    return best;
}
int main() {
    bool ok = true;
    {
        vector<int> a = {3,1,4}, c = {4,6,6};
        long long got = Solution().minimumCost(a, c, 1);
        if (got != 110) { ok = false; cout << "FAIL 3500 ex1 got " << got << "\n"; }
    }
    {
        vector<int> a = {4,8,5,1,14,2,2,12,1}, c = {7,2,8,4,2,2,1,1,2};
        long long got = Solution().minimumCost(a, c, 7);
        if (got != 985) { ok = false; cout << "FAIL 3500 ex2 got " << got << "\n"; }
    }
    mt19937 rng(3500);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 1, k = rng() % 20 + 1; vector<int> a(n), c(n);
        for (int i = 0; i < n; i++) { a[i] = rng() % 15 + 1; c[i] = rng() % 15 + 1; }
        long long g = Solution().minimumCost(a, c, k), b = brute(a, c, k);
        if (g != b) { ok = false; cout << "FAIL 3500 random got " << g << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 3500\n";
}
