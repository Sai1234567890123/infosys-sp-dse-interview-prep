// LC 1349 Maximum Students Taking Exam
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxStudents(vector<vector<char>>& seats) {
        int m = seats.size(), n = seats[0].size(), full = 1 << n;
        vector<int> good(m, 0);                       // bitmask of usable seats per row
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) if (seats[i][j] == '.') good[i] |= 1 << j;
        vector<int> dp(full, -1), ndp(full);          // dp[mask] = best total with previous row = mask
        dp[0] = 0;
        for (int i = 0; i < m; i++) {
            fill(ndp.begin(), ndp.end(), -1);
            for (int cur = good[i]; ; cur = (cur - 1) & good[i]) {     // subsets of good seats
                if ((cur & (cur << 1)) == 0) {                          // no two side by side
                    int c = __builtin_popcount(cur);
                    for (int p = 0; p < full; p++) {
                        if (dp[p] < 0) continue;
                        if ((cur << 1) & p || (cur >> 1) & p) continue;  // diagonal conflicts with row above
                        ndp[cur] = max(ndp[cur], dp[p] + c);
                    }
                }
                if (cur == 0) break;
            }
            swap(dp, ndp);
        }
        return *max_element(dp.begin(), dp.end());
    }
};
// ---- tests ----
int brute(vector<vector<char>> s) {
    int m = s.size(), n = s[0].size();
    vector<pair<int,int>> c;
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) if (s[i][j] == '.') c.push_back({i, j});
    int k = c.size(), best = 0;
    for (int mask = 0; mask < (1 << k); mask++) {
        bool okk = true;
        for (int a = 0; a < k && okk; a++) if (mask >> a & 1)
            for (int b = a + 1; b < k; b++) if (mask >> b & 1) {
                int di = abs(c[a].first - c[b].first), dj = abs(c[a].second - c[b].second);
                if (di <= 1 && dj == 1) { okk = false; break; }
            }
        if (okk) best = max(best, __builtin_popcount(mask));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<char>> s{{'#','.','#','#','.','#'},{'.','#','#','#','#','.'},{'#','.','#','#','.','#'}}; if (Solution().maxStudents(s) != 4) ok = false; }
    { vector<vector<char>> s{{'.','#'},{'#','#'},{'#','.'},{'#','#'},{'.','#'}}; if (Solution().maxStudents(s) != 3) ok = false; }
    { vector<vector<char>> s{{'#','.','.','.','#'},{'.','#','.','#','.'},{'.','.','#','.','.'},{'.','#','.','#','.'},{'#','.','.','.','#'}}; if (Solution().maxStudents(s) != 10) ok = false; }
    mt19937 rng(5);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 4, n = 1 + rng() % 4;
        vector<vector<char>> s(m, vector<char>(n));
        for (auto &r : s) for (auto &x : r) x = rng() % 4 ? '.' : '#';
        if (brute(s) != Solution().maxStudents(s)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1349" : "FAIL 1349") << "\n";
}
