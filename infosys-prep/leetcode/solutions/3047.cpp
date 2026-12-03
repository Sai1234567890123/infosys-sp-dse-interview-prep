// LC 3047 Find the Largest Area of Square Inside Two Rectangles
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long largestSquareArea(vector<vector<int>>& bottomLeft, vector<vector<int>>& topRight) {
        int n = bottomLeft.size();
        long long side = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) {
                // intersection of two axis-parallel rectangles is again a rectangle
                long long w = (long long)min(topRight[i][0], topRight[j][0]) - max(bottomLeft[i][0], bottomLeft[j][0]);
                long long h = (long long)min(topRight[i][1], topRight[j][1]) - max(bottomLeft[i][1], bottomLeft[j][1]);
                side = max(side, min(w, h));      // biggest square fitting in a w x h box (negative = no overlap)
            }
        return side * side;
    }
};
// ---- tests ----
// brute: mark unit cells covered by both rectangles, then largest all-covered square of cells
long long brute(vector<vector<int>>& bl, vector<vector<int>>& tr) {
    int n = bl.size(); long long best = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        int G = 12; vector<vector<int>> dp(G + 1, vector<int>(G + 1, 0));
        for (int x = 0; x < G; x++) for (int y = 0; y < G; y++) {
            auto in = [&](int k) { return bl[k][0] <= x && x + 1 <= tr[k][0] && bl[k][1] <= y && y + 1 <= tr[k][1]; };
            if (in(i) && in(j)) { dp[x + 1][y + 1] = 1 + min({dp[x][y], dp[x][y + 1], dp[x + 1][y]}); best = max(best, (long long)dp[x + 1][y + 1]); }
        }
    }
    return best * best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,1},{2,2},{3,1}}, b{{3,3},{4,4},{6,6}}; ok &= Solution().largestSquareArea(a, b) == 1; }
    { vector<vector<int>> a{{1,1},{1,3},{1,5}}, b{{5,5},{5,7},{5,9}}; ok &= Solution().largestSquareArea(a, b) == 4; }
    { vector<vector<int>> a{{1,1},{2,2},{1,2}}, b{{3,3},{4,4},{3,4}}; ok &= Solution().largestSquareArea(a, b) == 1; }
    { vector<vector<int>> a{{1,1},{3,3},{3,1}}, b{{2,2},{4,4},{4,2}}; ok &= Solution().largestSquareArea(a, b) == 0; }
    if (!ok) { cout << "FAIL 3047 examples\n"; return 0; }
    mt19937 rng(29);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 4; vector<vector<int>> a(n), b(n);
        for (int i = 0; i < n; i++) { int x = 1 + rng() % 9, y = 1 + rng() % 9;
            a[i] = {x, y}; b[i] = {x + 1 + (int)(rng() % (12 - x)), y + 1 + (int)(rng() % (12 - y))}; }
        if (Solution().largestSquareArea(a, b) != brute(a, b)) { cout << "FAIL 3047 brute\n"; return 0; }
    }
    cout << "OK 3047\n";
}
