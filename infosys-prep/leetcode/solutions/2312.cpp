// LC 2312 Selling Pieces of Wood
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long sellingWood(int m, int n, vector<vector<int>>& prices) {
        // dp[h][w] = best money from an h x w piece
        vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
        for (auto& p : prices) dp[p[0]][p[1]] = p[2];          // sell the piece whole
        for (int h = 1; h <= m; h++)
            for (int w = 1; w <= n; w++) {
                for (int a = 1; a <= h / 2; a++)                 // horizontal cut: a + (h-a)
                    dp[h][w] = max(dp[h][w], dp[a][w] + dp[h - a][w]);
                for (int b = 1; b <= w / 2; b++)                 // vertical cut: b + (w-b)
                    dp[h][w] = max(dp[h][w], dp[h][b] + dp[h][w - b]);
            }
        return dp[m][n];
    }
};
// ---- tests ----
map<pair<int,int>, long long> P;
long long naive(int h, int w) {          // plain recursion straight from the definition (small sizes only)
    long long best = P.count({h, w}) ? P[{h, w}] : 0;
    for (int a = 1; a < h; a++) best = max(best, naive(a, w) + naive(h - a, w));
    for (int b = 1; b < w; b++) best = max(best, naive(h, b) + naive(h, w - b));
    return best;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> p = {{1,4,2},{2,2,7},{2,1,3}};
        long long got = Solution().sellingWood(3, 5, p);
        if (got != 19) { ok = false; cout << "FAIL 2312 ex1 got " << got << "\n"; }
    }
    {
        vector<vector<int>> p = {{3,2,10},{1,4,2},{4,1,3}};
        long long got = Solution().sellingWood(4, 6, p);
        if (got != 32) { ok = false; cout << "FAIL 2312 ex2 got " << got << "\n"; }
    }
    mt19937 rng(2312);
    for (int t = 0; t < 300 && ok; t++) {
        int m = rng() % 4 + 1, n = rng() % 4 + 1;
        set<pair<int,int>> used; vector<vector<int>> p; P.clear();
        int cnt = rng() % 5 + 1;
        for (int i = 0; i < cnt; i++) {
            int h = rng() % m + 1, w = rng() % n + 1;
            if (used.count({h, w})) continue;
            used.insert({h, w}); int pr = rng() % 20 + 1; p.push_back({h, w, pr}); P[{h, w}] = pr;
        }
        long long a = Solution().sellingWood(m, n, p), b = naive(m, n);
        if (a != b) { ok = false; cout << "FAIL 2312 random got " << a << " exp " << b << "\n"; }
    }
    if (ok) cout << "OK 2312\n";
}
