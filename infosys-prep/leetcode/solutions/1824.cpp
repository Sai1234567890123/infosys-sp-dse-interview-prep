// LC 1824 Minimum Sideway Jumps
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minSideJumps(vector<int>& obstacles) {
        const int INF = 1e9;
        int dp[3] = {1, 0, 1};                 // at point 0 the frog is in lane 2 (index 1)
        for (size_t i = 1; i < obstacles.size(); i++) {
            int ob = obstacles[i] - 1;          // blocked lane index, or -1
            if (ob >= 0) dp[ob] = INF;          // cannot stand on an obstacle
            int best = min({dp[0], dp[1], dp[2]});
            for (int l = 0; l < 3; l++)         // side jump into any free lane at this point
                if (l != ob) dp[l] = min(dp[l], best + 1);
        }
        return min({dp[0], dp[1], dp[2]});
    }
};
// ---- tests ----
int brute(vector<int> &ob) {   // 0-1 BFS over (point, lane)
    int n = ob.size(); vector<vector<int>> d(n, vector<int>(3, 1e9)); deque<pair<int,int>> q;
    d[0][1] = 0; q.push_back({0, 1});
    while (!q.empty()) {
        auto [p, l] = q.front(); q.pop_front(); int c = d[p][l];
        if (p + 1 < n && ob[p + 1] != l + 1 && d[p + 1][l] > c) { d[p + 1][l] = c; q.push_front({p + 1, l}); }
        for (int m = 0; m < 3; m++) if (m != l && ob[p] != m + 1 && d[p][m] > c + 1) { d[p][m] = c + 1; q.push_back({p, m}); }
    }
    return *min_element(d[n - 1].begin(), d[n - 1].end());
}
int main() {
    bool ok = true; Solution s;
    { vector<int> o{0,1,2,3,0}; if (s.minSideJumps(o) != 2) ok = false; }
    { vector<int> o{0,1,1,3,3,0}; if (s.minSideJumps(o) != 0) ok = false; }
    { vector<int> o{0,2,1,0,3,0}; if (s.minSideJumps(o) != 2) ok = false; }
    mt19937 rng(10);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 10 + 1; vector<int> o(n + 1); for (auto &x : o) x = rng() % 4; o[0] = o[n] = 0;
        if (s.minSideJumps(o) != brute(o)) ok = false;
    }
    puts(ok ? "OK 1824" : "FAIL 1824");
}
