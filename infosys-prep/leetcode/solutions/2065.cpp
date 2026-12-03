// LC 2065 Maximum Path Quality of a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<pair<int,int>>> g;
    vector<int> vals, visits;                         // visits[v] = times v is on the current path
    int best = 0;
    void dfs(int u, int timeLeft, int quality) {
        if (u == 0) best = max(best, quality);        // every return to 0 is a valid finished path
        for (auto [v, t] : g[u]) {
            if (t > timeLeft) continue;
            bool firstTime = visits[v] == 0;          // a node's value counts only once
            visits[v]++;
            dfs(v, timeLeft - t, quality + (firstTime ? vals[v] : 0));
            visits[v]--;
        }
    }
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        int n = values.size();
        g.assign(n, {});
        for (auto& e : edges) { g[e[0]].push_back({e[1], e[2]}); g[e[1]].push_back({e[0], e[2]}); }
        vals = values;
        visits.assign(n, 0);
        visits[0] = 1;
        // time >= 10 per edge and maxTime <= 100, so a path has at most 10 edges: at most 4^10 paths
        dfs(0, maxTime, values[0]);
        return best;
    }
};
// ---- tests ----
long long brute(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
    int n = values.size();
    // reachable states (node, visited mask, time) explored with a set
    set<tuple<int,int,int>> seen; queue<tuple<int,int,int>> q;
    q.push({0, 1, 0}); seen.insert({0, 1, 0});
    long long best = 0;
    while (!q.empty()) {
        auto [u, mask, t] = q.front(); q.pop();
        if (u == 0) { long long s = 0; for (int i = 0; i < n; i++) if (mask >> i & 1) s += values[i]; best = max(best, s); }
        for (auto& e : edges) for (int side = 0; side < 2; side++) {
            int a = e[side], b = e[1 - side];
            if (a != u || t + e[2] > maxTime) continue;
            tuple<int,int,int> st = {b, mask | 1 << b, t + e[2]};
            if (seen.insert(st).second) q.push(st);
        }
    }
    return best;
}
int main() {
    bool good = true;
    auto check = [&](vector<int> v, vector<vector<int>> e, int T, int exp) {
        int got = Solution().maximalPathQuality(v, e, T);
        if (got != exp) { good = false; printf("FAIL 2065 got %d exp %d\n", got, exp); }
    };
    check({0,32,10,43}, {{0,1,10},{1,2,15},{0,3,10}}, 49, 75);
    check({5,10,15,20}, {{0,1,10},{1,2,10},{0,3,10}}, 30, 25);
    check({1,2,3,4}, {{0,1,10},{1,2,11},{2,3,12},{1,3,13}}, 50, 7);
    mt19937 rng(48);
    for (int t = 0; t < 300 && good; t++) {
        int n = 1 + rng() % 6;
        vector<int> deg(n, 0); vector<vector<int>> e;
        for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++)
            if (rng() % 2 && deg[a] < 4 && deg[b] < 4) { e.push_back({a, b, 10 + (int)(rng() % 25)}); deg[a]++; deg[b]++; }
        vector<int> v(n); for (auto& x : v) x = rng() % 100;
        int T = 10 + rng() % 91;
        check(v, e, T, (int)brute(v, e, T));
    }
    if (good) puts("OK 2065");
}
