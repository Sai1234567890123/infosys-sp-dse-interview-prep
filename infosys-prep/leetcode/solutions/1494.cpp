// LC 1494 Parallel Courses II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minNumberOfSemesters(int n, vector<vector<int>>& relations, int k) {
        vector<int> pre(n, 0);                     // pre[i] = bitmask of prerequisites of course i
        for (auto& r : relations) pre[r[1] - 1] |= 1 << (r[0] - 1);
        int full = (1 << n) - 1;
        vector<int> dp(1 << n, INT_MAX);           // dp[mask] = min semesters to finish exactly mask
        dp[0] = 0;
        for (int mask = 0; mask < full; mask++) {
            if (dp[mask] == INT_MAX) continue;
            int avail = 0;                         // courses not taken whose prereqs are all in mask
            for (int i = 0; i < n; i++)
                if (!(mask >> i & 1) && (pre[i] & mask) == pre[i]) avail |= 1 << i;
            if (__builtin_popcount(avail) <= k) {  // take everything available
                dp[mask | avail] = min(dp[mask | avail], dp[mask] + 1);
                continue;
            }
            for (int sub = avail; sub; sub = (sub - 1) & avail)   // else choose exactly k of them
                if (__builtin_popcount(sub) == k)
                    dp[mask | sub] = min(dp[mask | sub], dp[mask] + 1);
        }
        return dp[full];
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& rel, int k) {  // BFS over masks, try every valid subset of size 1..k
    vector<int> pre(n, 0); for (auto& r : rel) pre[r[1] - 1] |= 1 << (r[0] - 1);
    vector<int> d(1 << n, -1); d[0] = 0; queue<int> q; q.push(0);
    while (!q.empty()) { int m = q.front(); q.pop();
        for (int sub = 1; sub < (1 << n); sub++) {
            if (sub & m || __builtin_popcount(sub) > k) continue;
            bool good = true; for (int i = 0; i < n; i++) if (sub >> i & 1 && (pre[i] & m) != pre[i]) good = false;
            if (good && d[m | sub] < 0) { d[m | sub] = d[m] + 1; q.push(m | sub); } } }
    return d[(1 << n) - 1];
}
int main() {
    bool ok = true; Solution s;
    vector<vector<int>> a = {{2,1},{3,1},{1,4}}; ok &= s.minNumberOfSemesters(4, a, 2) == 3;
    vector<vector<int>> b = {{2,1},{3,1},{4,1},{1,5}}; ok &= s.minNumberOfSemesters(5, b, 2) == 4;
    vector<vector<int>> c = {}; ok &= s.minNumberOfSemesters(11, c, 2) == 6;
    mt19937 rng(3);
    for (int it = 0; it < 300; it++) {
        int n = rng() % 7 + 1, k = rng() % n + 1; vector<vector<int>> rel;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) rel.push_back({i + 1, j + 1});
        if (s.minNumberOfSemesters(n, rel, k) != brute(n, rel, k)) ok = false;
    }
    cout << (ok ? "OK 1494" : "FAIL 1494") << endl;
}
