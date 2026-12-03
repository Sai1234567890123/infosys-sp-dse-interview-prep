// LC 3429 Paint House IV
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long minCost(int n, vector<vector<int>>& cost) {
        // Paint the mirrored pairs (i, n-1-i) from the outside in.
        // dp[x][y] = min cost so far with house i colour x and house n-1-i colour y (x != y).
        const long long INF = LLONG_MAX / 4;
        vector<vector<long long>> dp(3, vector<long long>(3, INF));
        for (int x = 0; x < 3; x++)
            for (int y = 0; y < 3; y++)
                if (x != y) dp[x][y] = cost[0][x] + cost[n - 1][y];
        for (int i = 1; i < n / 2; i++) {
            int j = n - 1 - i;
            vector<vector<long long>> nd(3, vector<long long>(3, INF));
            for (int x = 0; x < 3; x++)
                for (int y = 0; y < 3; y++) {
                    if (x == y) continue;                       // mirrored houses differ
                    for (int px = 0; px < 3; px++)
                        for (int py = 0; py < 3; py++) {
                            if (px == x || py == y || dp[px][py] >= INF) continue;   // neighbours differ
                            nd[x][y] = min(nd[x][y], dp[px][py] + cost[i][x] + cost[j][y]);
                        }
                }
            dp = nd;
        }
        // the two middle houses are neighbours AND mirrors: already forced different by x != y
        long long best = INF;
        for (auto& row : dp) for (long long v : row) best = min(best, v);
        return best;
    }
};
// ---- tests ----
long long brute(int n, const vector<vector<int>>& c) {
    long long best = LLONG_MAX;
    int total = 1; for (int i = 0; i < n; i++) total *= 3;
    for (int m = 0; m < total; m++) {
        vector<int> col(n); int t = m;
        for (int i = 0; i < n; i++) { col[i] = t % 3; t /= 3; }
        bool good = true;
        for (int i = 0; i + 1 < n; i++) if (col[i] == col[i + 1]) good = false;
        for (int i = 0; i < n; i++) if (col[i] == col[n - 1 - i]) good = false;
        if (!good) continue;
        long long s = 0; for (int i = 0; i < n; i++) s += c[i][col[i]];
        best = min(best, s);
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](int n, vector<vector<int>> c, long long want, const char* tag) {
        long long r = Solution().minCost(n, c);
        if (r != want) { ok = false; cout << "FAIL 3429 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk(4, {{3,5,7},{6,2,9},{4,8,1},{7,3,5}}, 9, "ex1");
    chk(6, {{2,4,6},{5,3,8},{7,1,9},{4,6,2},{3,5,7},{8,2,4}}, 18, "ex2");
    mt19937 rng(73);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 * (1 + rng() % 5);
        vector<vector<int>> c(n, vector<int>(3));
        for (auto& r : c) for (auto& x : r) x = rng() % 10;
        chk(n, c, brute(n, c), "brute");
    }
    cout << (ok ? "OK 3429" : "FAIL 3429") << "\n";
}
