// LC 1235 Maximum Profit in Job Scheduling
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = startTime.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return endTime[a] < endTime[b]; });
        vector<int> ends(n);
        for (int i = 0; i < n; i++) ends[i] = endTime[idx[i]];
        vector<int> dp(n + 1, 0);                    // dp[i] = best using the first i jobs by end time
        for (int i = 1; i <= n; i++) {
            int j = idx[i - 1];
            // number of jobs ending at or before this job's start
            int p = upper_bound(ends.begin(), ends.begin() + i - 1, startTime[j]) - ends.begin();
            dp[i] = max(dp[i - 1], dp[p] + profit[j]);   // skip it, or take it after a compatible prefix
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(vector<int>& s, vector<int>& e, vector<int>& p) {
    int n = s.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        bool okk = true; int sum = 0;
        for (int i = 0; i < n && okk; i++) if (m >> i & 1) {
            sum += p[i];
            for (int j = i + 1; j < n; j++) if (m >> j & 1) if (s[i] < e[j] && s[j] < e[i]) okk = false;
        }
        if (okk) best = max(best, sum);
    }
    return best;
}
int main() {
    Solution sol; bool ok = true;
    vector<int> s1 = {1,2,3,3}, e1 = {3,4,5,6}, p1 = {50,10,40,70};
    vector<int> s2 = {1,2,3,4,6}, e2 = {3,5,10,6,9}, p2 = {20,20,100,70,60};
    vector<int> s3 = {1,1,1}, e3 = {2,3,4}, p3 = {5,6,4};
    ok &= sol.jobScheduling(s1, e1, p1) == 120;
    ok &= sol.jobScheduling(s2, e2, p2) == 150;
    ok &= sol.jobScheduling(s3, e3, p3) == 6;
    mt19937 rng(18);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 9 + 1; vector<int> s(n), e(n), p(n);
        for (int i = 0; i < n; i++) { s[i] = rng() % 10 + 1; e[i] = s[i] + rng() % 5 + 1; p[i] = rng() % 20 + 1; }
        if (sol.jobScheduling(s, e, p) != brute(s, e, p)) ok = false;
    }
    puts(ok ? "OK 1235" : "FAIL 1235");
}
