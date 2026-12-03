// LC 3544 Subtree Inversion Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long subtreeInversionSum(vector<vector<int>>& edges, vector<int>& nums, int k) {
        int n = nums.size();
        vector<vector<int>> g(n);
        for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
        // BFS order from the root; processing it backwards visits children before parents
        vector<int> order = {0}, par(n, -1);
        par[0] = n;
        for (size_t i = 0; i < order.size(); i++)
            for (int v : g[order[i]]) if (par[v] == -1) { par[v] = order[i]; order.push_back(v); }
        // State of a node: d = distance to the nearest inverted ancestor, capped at k (k = "may invert"),
        // p = parity of inverted ancestors (1 means its value is currently negated).
        // dp[u][d][p] = best sum of u's subtree. Children sums are accumulated into the parent:
        // sumNo[u][d][p] = sum over children v of dp[v][min(d+1,k)][p]   (u not inverted)
        // sumInv[u][p]   = sum over children v of dp[v][1][p^1]          (u inverted)
        auto id = [&](int d, int p) { return d * 2 + p; };
        vector<vector<long long>> sumNo(n);          // allocated when the first child reports
        vector<array<long long, 2>> sumInv(n, {0, 0});
        long long answer = 0;
        for (int i = n - 1; i >= 0; i--) {
            int u = order[i];
            if (sumNo[u].empty()) sumNo[u].assign(2 * (k + 1), 0);        // leaf
            vector<long long> dp(2 * (k + 1));
            for (int d = 1; d <= k; d++)
                for (int p = 0; p < 2; p++) {
                    long long val = p ? -nums[u] : nums[u];
                    long long best = val + sumNo[u][id(d, p)];            // do not invert u
                    if (d == k) best = max(best, -val + sumInv[u][p]);    // invert u (far enough)
                    dp[id(d, p)] = best;
                }
            if (u == 0) { answer = dp[id(k, 0)]; break; }               // root: no inverted ancestor
            int pu = par[u];
            if (sumNo[pu].empty()) sumNo[pu].assign(2 * (k + 1), 0);
            for (int d = 1; d <= k; d++)
                for (int p = 0; p < 2; p++) sumNo[pu][id(d, p)] += dp[id(min(d + 1, k), p)];
            for (int p = 0; p < 2; p++) sumInv[pu][p] += dp[id(1, p ^ 1)];
            vector<long long>().swap(sumNo[u]);                            // free memory early
        }
        return answer;
    }
};
// ---- tests ----
long long brute(vector<vector<int>>& edges, vector<int>& nums, int k) {
    int n = nums.size(); vector<vector<int>> g(n);
    for (auto& e : edges) { g[e[0]].push_back(e[1]); g[e[1]].push_back(e[0]); }
    vector<int> par(n, -1), dep(n, 0), order = {0}; vector<bool> seen(n, false); seen[0] = true;
    for (size_t i = 0; i < order.size(); i++) {
        int u = order[i];
        for (int v : g[u]) if (!seen[v]) { seen[v] = true; par[v] = u; dep[v] = dep[u] + 1; order.push_back(v); }
    }
    long long best = LLONG_MIN;
    for (int m = 0; m < (1 << n); m++) {
        bool ok = true; long long s = 0;
        for (int v = 0; v < n && ok; v++) {
            int sign = 1;
            for (int a = v; ; a = par[a]) {   // walk to the root
                if (m >> a & 1) {
                    sign = -sign;
                    if (a != v && (m >> v & 1) && dep[v] - dep[a] < k) ok = false;
                }
                if (a == 0) break;
            }
            s += sign * nums[v];
        }
        if (ok) best = max(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> E = {{{0,1},{0,2},{1,3},{1,4},{2,5},{2,6}}, {{0,1},{1,2},{2,3},{3,4}}, {{0,1},{0,2}}};
    vector<vector<int>> N = {{4,-8,-6,3,7,-2,5}, {-1,3,-2,4,-5}, {0,-1,-2}};
    vector<int> K = {2, 2, 3}; vector<long long> out = {27, 9, 3};
    for (int i = 0; i < 3; i++) if (Solution().subtreeInversionSum(E[i], N[i], K[i]) != out[i]) { ok = false; cout << "FAIL 3544 ex" << i + 1 << "\n"; }
    mt19937 rng(7);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 2, k = rng() % 4 + 1; vector<vector<int>> e; vector<int> a(n);
        for (int i = 1; i < n; i++) { int q = rng() % i; if (rng() % 2) e.push_back({q, i}); else e.push_back({i, q}); }
        for (auto& x : a) x = (int)(rng() % 21) - 10;
        if (Solution().subtreeInversionSum(e, a, k) != brute(e, a, k)) { ok = false; cout << "FAIL 3544 brute\n"; }
    }
    {   // timing: a chain of 5*10^4 nodes with k = 50
        int n = 50000; vector<vector<int>> e; vector<int> a(n);
        for (int i = 1; i < n; i++) e.push_back({i - 1, i});
        for (auto& x : a) x = (int)(rng() % 100001) - 50000;
        auto t0 = chrono::steady_clock::now();
        Solution().subtreeInversionSum(e, a, 50);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (ms > 2000) { ok = false; cout << "FAIL 3544 slow " << ms << "ms\n"; }
    }
    if (ok) cout << "OK 3544\n";
}
