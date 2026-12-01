// LC 1774 Closest Dessert Cost
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int best, target;
    void better(int c) {   // closer wins; on a tie the cheaper cost wins
        if (abs(c - target) < abs(best - target) || (abs(c - target) == abs(best - target) && c < best)) best = c;
    }
    void dfs(vector<int>& tops, int i, int cost) {
        better(cost);
        if (i == (int)tops.size() || cost >= target) return;   // adding more only moves further away
        for (int take = 0; take <= 2; take++)                   // 0, 1 or 2 of topping i
            dfs(tops, i + 1, cost + take * tops[i]);
    }
public:
    int closestCost(vector<int>& baseCosts, vector<int>& toppingCosts, int target) {
        this->target = target;
        best = baseCosts[0];
        for (int b : baseCosts) dfs(toppingCosts, 0, b);
        return best;
    }
};
// ---- tests ----
int brute(vector<int> &bs, vector<int> &ts, int target) {   // reachable-sum DP
    const int LIM = 40001; vector<char> can(LIM, 0);
    for (int b : bs) can[b] = 1;
    for (int t : ts) for (int rep = 0; rep < 2; rep++) for (int c = LIM - 1; c >= t; c--) if (can[c - t]) can[c] = 1;
    int best = -1; for (int c = 0; c < LIM; c++) if (can[c] && (best < 0 || abs(c - target) < abs(best - target))) best = c;
    return best;
}
int main() {
    bool ok = true; Solution s;
    { vector<int> b{1,7}, t{3,4}; if (s.closestCost(b, t, 10) != 10) ok = false; }
    { vector<int> b{2,3}, t{4,5,100}; if (s.closestCost(b, t, 18) != 17) ok = false; }
    { vector<int> b{3,10}, t{2,5}; if (s.closestCost(b, t, 9) != 8) ok = false; }
    mt19937 rng(28);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 4 + 1, m = rng() % 5 + 1; vector<int> b(n), tp(m); for (auto &x : b) x = rng() % 50 + 1; for (auto &x : tp) x = rng() % 30 + 1;
        int tg = rng() % 150 + 1;
        if (s.closestCost(b, tp, tg) != brute(b, tp, tg)) ok = false;
    }
    { vector<int> b(10, 1), t(10, 1); if (s.closestCost(b, t, 10000) != 21) ok = false; }
    puts(ok ? "OK 1774" : "FAIL 1774");
}
