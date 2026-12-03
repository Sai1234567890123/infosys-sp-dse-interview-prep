// LC 1723 Find Minimum Time to Finish All Jobs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumTimeRequired(vector<int>& jobs, int k) {
        int n = jobs.size(), full = (1 << n) - 1;
        vector<int> sum(1 << n, 0);                  // sum[mask] = total time of the jobs in mask
        for (int mask = 1; mask <= full; mask++) {
            int low = __builtin_ctz(mask);
            sum[mask] = sum[mask & (mask - 1)] + jobs[low];
        }
        vector<int> dp = sum;                        // 1 worker: dp[mask] = sum[mask]
        for (int w = 2; w <= k; w++) {
            vector<int> nd(1 << n, INT_MAX);
            for (int mask = 0; mask <= full; mask++)
                // the new worker takes submask s; the earlier w-1 workers handle the rest
                for (int s = mask; ; s = (s - 1) & mask) {
                    nd[mask] = min(nd[mask], max(dp[mask ^ s], sum[s]));
                    if (s == 0) break;
                }
            dp = nd;
        }
        return dp[full];
    }
};
// ---- tests ----
int brute(vector<int>& jobs, int k) {
    int n = jobs.size(), best = INT_MAX;
    vector<int> who(n, 0);
    while (true) {
        vector<int> load(k, 0);
        for (int i = 0; i < n; i++) load[who[i]] += jobs[i];
        best = min(best, *max_element(load.begin(), load.end()));
        int i = 0;
        while (i < n && who[i] == k - 1) who[i++] = 0;
        if (i == n) break;
        who[i]++;
    }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> j, int k, int exp) {
        int got = Solution().minimumTimeRequired(j, k);
        if (got != exp) { good = false; printf("FAIL 1723 got %d exp %d\n", got, exp); }
    };
    check({3,2,3}, 3, 3);
    check({1,2,4,7,8}, 2, 11);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 7, k = 1 + rng() % min(n, 4);
        vector<int> j(n);
        for (auto& x : j) x = 1 + rng() % 20;
        check(j, k, brute(j, k));
    }
    if (good) puts("OK 1723");
}
