// LC 3250 Find the Count of Monotonic Pairs I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countOfPairs(vector<int>& nums) {
        const int MOD = 1e9 + 7, M = 50;
        int n = nums.size();
        // dp[v] = ways with arr1[i] == v (arr2[i] = nums[i] - v is then fixed)
        vector<long long> dp(M + 1, 0);
        for (int v = 0; v <= nums[0]; v++) dp[v] = 1;
        for (int i = 1; i < n; i++) {
            // need arr1[i] >= arr1[i-1] and arr2[i] <= arr2[i-1]
            // <=> arr1[i] >= arr1[i-1] + max(0, nums[i] - nums[i-1])
            int d = max(0, nums[i] - nums[i - 1]);
            vector<long long> pre(M + 2, 0), nd(M + 1, 0);
            for (int v = 0; v <= M; v++) pre[v + 1] = (pre[v] + dp[v]) % MOD;
            for (int v = d; v <= nums[i]; v++) nd[v] = pre[v - d + 1]; // sum of dp[0..v-d]
            dp = nd;
        }
        long long ans = 0;
        for (long long x : dp) ans = (ans + x) % MOD;
        return ans;
    }
};
// ---- tests ----
long long brute(vector<int>& a) {
    int n = a.size(); long long c = 0;
    vector<int> x(n);
    function<void(int)> rec = [&](int i) {
        if (i == n) { c++; return; }
        for (int v = 0; v <= a[i]; v++) {
            if (i && (v < x[i-1] || a[i] - v > a[i-1] - x[i-1])) continue;
            x[i] = v; rec(i + 1);
        }
    };
    rec(0); return c;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int e) { if (Solution().countOfPairs(a) != e) ok = false, cout << "FAIL 3250 ex\n"; };
    chk({2,3,2}, 4); chk({5,5,5,5}, 126);
    mt19937 rng(4);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 5 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 7 + 1;
        if (Solution().countOfPairs(a) != brute(a)) { ok = false; cout << "FAIL 3250 brute\n"; break; }
    }
    if (ok) cout << "OK 3250\n";
}
