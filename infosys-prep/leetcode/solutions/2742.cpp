// LC 2742 Painting the Walls
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int paintWalls(vector<int>& cost, vector<int>& time) {
        int n = cost.size();
        // Paying for wall i "covers" time[i] + 1 walls: itself plus time[i] walls the free painter
        // paints meanwhile. Need covered >= n at minimum cost (0/1 knapsack, capacity capped at n).
        const long long INF = LLONG_MAX / 4;
        vector<long long> dp(n + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < n; i++)
            for (int j = n; j >= 0; j--) {             // backwards: each wall paid at most once
                if (dp[j] == INF) continue;
                int nj = min(n, j + time[i] + 1);
                dp[nj] = min(dp[nj], dp[j] + cost[i]);
            }
        return dp[n];
    }
};
// ---- tests ----
int brute(vector<int>& c, vector<int>& t) {
    int n = c.size(), best = INT_MAX;
    for (int m = 0; m < (1 << n); m++) {
        int tt = 0, cc = 0, k = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) tt += t[i], cc += c[i], k++;
        if (tt >= n - k) best = min(best, cc);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> c, vector<int> t, int e) { if (Solution().paintWalls(c, t) != e) ok = false, cout << "FAIL 2742 ex\n"; };
    chk({1,2,3,2}, {1,2,3,2}, 3); chk({2,3,4,2}, {1,1,1,1}, 4);
    mt19937 rng(23);
    for (int t = 0; t < 300; t++) {
        int n = rng()%10+1; vector<int> c(n), tm(n); for (int i = 0; i < n; i++) c[i] = rng()%20+1, tm[i] = rng()%4+1;
        if (Solution().paintWalls(c, tm) != brute(c, tm)) { ok = false; cout << "FAIL 2742 brute\n"; break; }
    }
    if (ok) cout << "OK 2742\n";
}
