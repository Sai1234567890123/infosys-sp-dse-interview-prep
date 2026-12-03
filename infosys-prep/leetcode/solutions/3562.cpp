// LC 3562 Maximum Profit from Trading Stocks with Discounts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProfit(int n, vector<int>& present, vector<int>& future, vector<vector<int>>& hierarchy, int budget) {
        vector<vector<int>> ch(n);
        for (auto& h : hierarchy) ch[h[0] - 1].push_back(h[1] - 1);
        B = budget;
        auto res = dfs(0, ch, present, future);
        return res[0][budget];                       // the CEO has no boss, so no discount
    }
private:
    int B;
    // max-plus knapsack merge: c[x+y] = max(a[x] + b[y])
    vector<int> merge(const vector<int>& a, const vector<int>& b) {
        vector<int> c(B + 1, 0);
        for (int x = 0; x <= B; x++)
            for (int y = 0; x + y <= B; y++) c[x + y] = max(c[x + y], a[x] + b[y]);
        return c;
    }
    // returns r[d][c]: best profit inside u's subtree with spend <= c, d = 1 if u's boss bought (discount)
    array<vector<int>, 2> dfs(int u, vector<vector<int>>& ch, vector<int>& pr, vector<int>& fu) {
        vector<int> skip(B + 1, 0), take(B + 1, 0);  // children merged when u does not buy / buys
        for (int v : ch[u]) {
            auto r = dfs(v, ch, pr, fu);
            skip = merge(skip, r[0]);                // u not bought -> child pays full price
            take = merge(take, r[1]);                // u bought -> child gets the discount
        }
        array<vector<int>, 2> res;
        for (int d = 0; d < 2; d++) {
            int cost = d ? pr[u] / 2 : pr[u];
            res[d] = skip;                           // option 1: u does not buy
            for (int c = cost; c <= B; c++)          // option 2: u buys
                res[d][c] = max(res[d][c], take[c - cost] + fu[u] - cost);
        }
        return res;
    }
};
// ---- tests ----
int brute(int n, vector<int>& pr, vector<int>& fu, vector<vector<int>>& h, int budget) {
    vector<int> boss(n, -1); for (auto& e : h) boss[e[1] - 1] = e[0] - 1;
    int best = 0;
    for (int m = 0; m < (1 << n); m++) {
        int cost = 0, prof = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) {
            int c = (boss[i] >= 0 && (m >> boss[i] & 1)) ? pr[i] / 2 : pr[i];
            cost += c; prof += fu[i] - c;
        }
        if (cost <= budget) best = max(best, prof);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<int> ns = {2, 2, 3, 3}, bs = {3, 4, 10, 7}, out = {5, 4, 10, 12};
    vector<vector<int>> P = {{1,2},{3,4},{4,6,8},{5,2,3}}, F = {{4,3},{5,8},{7,9,11},{8,5,6}};
    vector<vector<vector<int>>> H = {{{1,2}},{{1,2}},{{1,2},{1,3}},{{1,2},{2,3}}};
    for (int i = 0; i < 4; i++) if (Solution().maxProfit(ns[i], P[i], F[i], H[i], bs[i]) != out[i]) { ok = false; cout << "FAIL 3562 ex" << i + 1 << "\n"; }
    mt19937 rng(6);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 10 + 1, b = rng() % 60 + 1; vector<int> pr(n), fu(n); vector<vector<int>> h;
        for (int i = 0; i < n; i++) { pr[i] = rng() % 20 + 1; fu[i] = rng() % 20 + 1; }
        vector<int> perm(n); iota(perm.begin(), perm.end(), 1); shuffle(perm.begin() + 1, perm.end(), rng);
        for (int i = 1; i < n; i++) h.push_back({perm[rng() % i], perm[i]});
        if (Solution().maxProfit(n, pr, fu, h, b) != brute(n, pr, fu, h, b)) { ok = false; cout << "FAIL 3562 brute\n"; }
    }
    if (ok) cout << "OK 3562\n";
}
