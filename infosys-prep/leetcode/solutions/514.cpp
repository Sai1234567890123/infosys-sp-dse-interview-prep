// LC 514 Freedom Trail
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findRotateSteps(string ring, string key) {
        int n = ring.size(), m = key.size();
        vector<vector<int>> pos(26);                  // where each letter sits on the ring
        for (int j = 0; j < n; j++) pos[ring[j] - 'a'].push_back(j);
        const int INF = INT_MAX / 2;
        // dp[j] = min rotations so far, with ring position j at 12:00 right after spelling key[i]
        vector<int> dp(n, INF);
        for (int j : pos[key[0] - 'a']) dp[j] = min(j, n - j);            // from position 0
        for (int i = 1; i < m; i++) {
            vector<int> nd(n, INF);
            for (int j : pos[key[i] - 'a'])
                for (int p : pos[key[i - 1] - 'a']) {
                    int d = abs(j - p);
                    nd[j] = min(nd[j], dp[p] + min(d, n - d));               // shorter way around
                }
            dp = nd;
        }
        return *min_element(dp.begin(), dp.end()) + m;   // + one button press per key char
    }
};
// ---- tests ----
int brute(const string& ring, const string& key) {   // BFS over (chars spelled, position), each move costs 1
    int n = ring.size(), m = key.size();
    vector<vector<int>> d(m + 1, vector<int>(n, -1)); d[0][0] = 0;
    queue<pair<int,int>> q; q.push({0, 0});
    while (!q.empty()) {
        auto [k, p] = q.front(); q.pop();
        if (k == m) return d[k][p];
        vector<pair<int,int>> nb{{k, (p + 1) % n}, {k, (p + n - 1) % n}};
        if (ring[p] == key[k]) nb.push_back({k + 1, p});
        for (auto [a, b] : nb) if (d[a][b] < 0) { d[a][b] = d[k][p] + 1; q.push({a, b}); }
    }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().findRotateSteps("godding", "gd") == 4;
    ok &= Solution().findRotateSteps("godding", "godding") == 13;
    mt19937 rng(53);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10, m = 1 + rng() % 8; string r, k;
        for (int i = 0; i < n; i++) r += 'a' + rng() % 3;
        for (int i = 0; i < m; i++) k += r[rng() % n];
        if (Solution().findRotateSteps(r, k) != brute(r, k)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 514" : "FAIL 514") << "\n";
}
