// LC 2256 Minimum Average Difference
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long total = 0, prefix = 0;   // sums reach 10^10, so use long long
        for (int x : nums) total += x;
        long long bestDiff = LLONG_MAX; int bestIdx = 0;
        for (int i = 0; i < n; i++) {
            prefix += nums[i];
            long long left = prefix / (i + 1);
            long long right = (i == n - 1) ? 0 : (total - prefix) / (n - i - 1);  // empty suffix -> 0
            long long d = llabs(left - right);
            if (d < bestDiff) { bestDiff = d; bestIdx = i; }   // strict < keeps the smallest index
        }
        return bestIdx;
    }
};
// ---- tests ----
int brute(vector<int>& a) {
    int n = a.size(), bi = 0; long long bd = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        long long l = 0, r = 0; for (int j = 0; j <= i; j++) l += a[j]; for (int j = i+1; j < n; j++) r += a[j];
        long long d = llabs(l/(i+1) - (i==n-1 ? 0 : r/(n-i-1)));
        if (d < bd) { bd = d; bi = i; }
    }
    return bi;
}
int main() {
    bool ok = true;
    vector<pair<vector<int>,int>> ex = {{{2,5,3,9,5,3},3},{{0},0}};
    for (auto& [v, e] : ex) if (Solution().minimumAverageDifference(v) != e) { ok = false; printf("FAIL 2256 example\n"); }
    mt19937 rng(11);
    for (int it = 0; it < 500; it++) {
        vector<int> v(rng()%10+1); for (auto& x : v) x = rng()%20;
        if (Solution().minimumAverageDifference(v) != brute(v)) { ok = false; printf("FAIL 2256 brute\n"); break; }
    }
    if (ok) printf("OK 2256\n");
}
