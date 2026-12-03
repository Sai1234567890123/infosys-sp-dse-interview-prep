// LC 2790 Maximum Number of Groups With Increasing Length
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxIncreasingGroups(vector<int>& usageLimits) {
        vector<int> u = usageLimits;
        sort(u.begin(), u.end());                 // small limits first
        long long total = 0;                       // usable copies so far (sum can reach 1e14)
        int groups = 0;
        for (int x : u) {
            total += x;
            // groups 1..g+1 need (g+1)(g+2)/2 slots; with limits sorted ascending,
            // having enough total copies is enough to fill them with distinct numbers
            if (total >= (long long)(groups + 1) * (groups + 2) / 2) groups++;
        }
        return groups;
    }
};
// ---- tests ----
// brute: k groups of sizes 1..k are feasible iff a max-flow (number -> group, cap 1) saturates
struct Flow {
    int n; vector<vector<int>> cap;
    Flow(int n) : n(n), cap(n, vector<int>(n, 0)) {}
    int dfs(int u, int t, int f, vector<int>& vis) {
        if (u == t) return f;
        vis[u] = 1;
        for (int v = 0; v < n; v++)
            if (!vis[v] && cap[u][v] > 0) {
                int d = dfs(v, t, min(f, cap[u][v]), vis);
                if (d > 0) { cap[u][v] -= d; cap[v][u] += d; return d; }
            }
        return 0;
    }
    int maxflow(int s, int t) {
        int f = 0;
        while (true) { vector<int> vis(n, 0); int d = dfs(s, t, INT_MAX, vis); if (!d) break; f += d; }
        return f;
    }
};
int brute(vector<int>& u) {
    int n = u.size(), best = 0;
    for (int k = 1; k <= n; k++) {
        Flow F(n + k + 2); int s = n + k, t = n + k + 1;
        for (int i = 0; i < n; i++) { F.cap[s][i] = min(u[i], k); for (int j = 0; j < k; j++) F.cap[i][n + j] = 1; }
        for (int j = 0; j < k; j++) F.cap[n + j][t] = j + 1;
        if (F.maxflow(s, t) == k * (k + 1) / 2) best = k;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> a{1,2,5}; ok &= Solution().maxIncreasingGroups(a) == 3; }
    { vector<int> a{2,1,2}; ok &= Solution().maxIncreasingGroups(a) == 2; }
    { vector<int> a{1,1}; ok &= Solution().maxIncreasingGroups(a) == 1; }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 7;
        vector<int> a(n); for (auto &x : a) x = 1 + rng() % 8;
        if (Solution().maxIncreasingGroups(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2790" : "FAIL 2790") << "\n";
}
