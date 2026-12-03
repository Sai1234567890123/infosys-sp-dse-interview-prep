// LC 2463 Minimum Total Distance Traveled
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minimumTotalDistance(vector<int>& robot, vector<vector<int>>& factory) {
        sort(robot.begin(), robot.end());
        sort(factory.begin(), factory.end());
        int n = robot.size(), m = factory.size();
        const long long INF = LLONG_MAX / 4;
        // dp[i][j] = min cost to repair robots i.. using factories j..
        // (in an optimal plan, sorted robots go to sorted factories in order, no crossing)
        vector<vector<long long>> dp(n + 1, vector<long long>(m + 1, INF));
        for (int j = 0; j <= m; j++) dp[n][j] = 0;
        for (int j = m - 1; j >= 0; j--)
            for (int i = n - 1; i >= 0; i--) {
                dp[i][j] = dp[i][j + 1];                 // factory j repairs nobody
                long long cost = 0;
                for (int k = 1; k <= factory[j][1] && i + k <= n; k++) {   // factory j takes robots i..i+k-1
                    cost += llabs((long long)robot[i + k - 1] - factory[j][0]);
                    if (dp[i + k][j + 1] < INF) dp[i][j] = min(dp[i][j], cost + dp[i + k][j + 1]);
                }
            }
        return dp[0][0];
    }
};
// ---- tests ----
long long best;
void rec(const vector<int>& r, const vector<vector<int>>& f, vector<int>& cap, int i, long long cost) {
    if (cost >= best) return;
    if (i == (int)r.size()) { best = cost; return; }
    for (size_t j = 0; j < f.size(); j++) if (cap[j] > 0) { cap[j]--; rec(r, f, cap, i + 1, cost + llabs((long long)r[i] - f[j][0])); cap[j]++; }
}
long long brute(vector<int> r, vector<vector<int>> f) {
    vector<int> cap; for (auto& x : f) cap.push_back(x[1]); best = LLONG_MAX; rec(r, f, cap, 0, 0); return best;
}
int main() {
    bool ok = true;
    { vector<int> r{0,4,6}; vector<vector<int>> f{{2,2},{6,2}}; ok &= Solution().minimumTotalDistance(r, f) == 4; }
    { vector<int> r{1,-1}; vector<vector<int>> f{{-2,1},{2,1}}; ok &= Solution().minimumTotalDistance(r, f) == 2; }
    if (!ok) { cout << "FAIL 2463 examples\n"; return 0; }
    mt19937 rng(149);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 5, m = 1 + rng() % 3; set<int> rp, fp;
        while ((int)rp.size() < n) rp.insert((int)(rng() % 21) - 10);
        while ((int)fp.size() < m) fp.insert((int)(rng() % 21) - 10);
        vector<int> r(rp.begin(), rp.end()); shuffle(r.begin(), r.end(), rng);
        vector<vector<int>> f; int total = 0; for (int p : fp) { int l = rng() % (n + 1); f.push_back({p, l}); total += l; }
        if (total < n) f[0][1] += n - total;
        shuffle(f.begin(), f.end(), rng);
        if (Solution().minimumTotalDistance(r, f) != brute(r, f)) { ok = false; break; }
    }
    cout << (ok ? "OK 2463" : "FAIL 2463 brute") << "\n";
}
