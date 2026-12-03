// LC 3538 Merge Operations for Minimum Travel Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minTravelTime(int l, int n, int k, vector<int>& position, vector<int>& time) {
        // After merges, a kept sign j carries time[p+1] + ... + time[j], where p is the previous kept sign.
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + time[i];
        const int INF = INT_MAX / 2;
        // dp[j][p][r]: last kept sign j, previous kept sign p, r signs removed so far
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(k + 1, INF)));
        dp[0][0][0] = 0;                                  // sign 0 is kept; its time is time[0]
        int ans = INF;
        for (int j = 0; j < n; j++)
            for (int p = 0; p <= j; p++)
                for (int r = 0; r <= k; r++) {
                    int cur = dp[j][p][r];
                    if (cur >= INF) continue;
                    if (j == n - 1) { if (r == k) ans = min(ans, cur); continue; }
                    int tj = (j == 0) ? time[0] : pre[j + 1] - pre[p + 1];   // merged time at sign j
                    for (int q = j + 1; q < n && r + (q - j - 1) <= k; q++) { // next kept sign q
                        int cost = cur + (position[q] - position[j]) * tj;
                        int& nx = dp[q][j][r + q - j - 1];
                        nx = min(nx, cost);
                    }
                }
        return ans;
    }
};
// ---- tests ----
// brute: really perform every sequence of k merges
int bruteBest;
void rec(vector<int> pos, vector<int> tm, int k) {
    if (k == 0) {
        int c = 0; for (size_t i = 0; i + 1 < pos.size(); i++) c += (pos[i + 1] - pos[i]) * tm[i];
        bruteBest = min(bruteBest, c); return;
    }
    for (size_t i = 1; i + 1 < pos.size(); i++) {
        vector<int> p2 = pos, t2 = tm;
        t2[i + 1] += t2[i];
        p2.erase(p2.begin() + i); t2.erase(t2.begin() + i);
        rec(p2, t2, k - 1);
    }
}
int main() {
    bool ok = true;
    {
        vector<int> p = {0,3,8,10}, t = {5,8,3,6};
        int got = Solution().minTravelTime(10, 4, 1, p, t);
        if (got != 62) { ok = false; cout << "FAIL 3538 ex1 got " << got << "\n"; }
    }
    {
        vector<int> p = {0,1,2,3,5}, t = {8,3,9,3,3};
        int got = Solution().minTravelTime(5, 5, 1, p, t);
        if (got != 34) { ok = false; cout << "FAIL 3538 ex2 got " << got << "\n"; }
    }
    mt19937 rng(3538);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 6 + 2, k = rng() % (n - 1);
        if (k > n - 2) k = n - 2;
        set<int> s{0}; while ((int)s.size() < n) s.insert(rng() % 15 + 1);
        vector<int> pos(s.begin(), s.end()), tm(n);
        for (auto& x : tm) x = rng() % 9 + 1;
        bruteBest = INT_MAX; rec(pos, tm, k);
        int g = Solution().minTravelTime(pos.back(), n, k, pos, tm);
        if (g != bruteBest) { ok = false; cout << "FAIL 3538 random got " << g << " exp " << bruteBest << "\n"; }
    }
    if (ok) cout << "OK 3538\n";
}
