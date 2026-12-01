// LC 1105 Filling Bookcase Shelves
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = books.size();
        // dp[i] = min height to place the first i books
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            int width = 0, height = 0;
            // try books j..i (1-based) as the last shelf, growing it leftwards
            for (int j = i; j >= 1; j--) {
                width += books[j-1][0];
                if (width > shelfWidth) break;
                height = max(height, books[j-1][1]);
                dp[i] = min(dp[i], dp[j-1] + height);
            }
        }
        return dp[n];
    }
};
// ---- tests ----
int brute(vector<vector<int>>& b, int W) {
    int n = b.size(), best = INT_MAX;
    for (int mask = 0; mask < (1 << (n-1)); mask++) {   // bit i set = new shelf after book i
        int total = 0, w = 0, h = 0; bool ok = true;
        for (int i = 0; i < n; i++) {
            w += b[i][0]; h = max(h, b[i][1]); if (w > W) { ok = false; break; }
            if (i == n-1 || (mask >> i & 1)) { total += h; w = 0; h = 0; }
        }
        if (ok) best = min(best, total);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> b1 = {{1,1},{2,3},{2,3},{1,1},{1,1},{1,1},{1,2}}, b2 = {{1,3},{2,4},{3,2}};
    if (Solution().minHeightShelves(b1, 4) != 6) { ok = false; printf("FAIL 1105 ex1\n"); }
    if (Solution().minHeightShelves(b2, 6) != 4) { ok = false; printf("FAIL 1105 ex2\n"); }
    mt19937 rng(23);
    for (int it = 0; it < 500; it++) {
        int W = rng()%6+1; vector<vector<int>> b(rng()%10+1); for (auto& x : b) x = {(int)(rng()%W+1), (int)(rng()%9+1)};
        if (Solution().minHeightShelves(b, W) != brute(b, W)) { ok = false; printf("FAIL 1105 brute\n"); break; }
    }
    if (ok) printf("OK 1105\n");
}
