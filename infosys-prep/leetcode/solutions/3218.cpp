// LC 3218 Minimum Cost for Cutting Cake I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumCost(int m, int n, vector<int>& horizontalCut, vector<int>& verticalCut) {
        sort(horizontalCut.rbegin(), horizontalCut.rend());
        sort(verticalCut.rbegin(), verticalCut.rend());
        int i = 0, j = 0, hPieces = 1, vPieces = 1, cost = 0;
        // always make the most expensive remaining cut first, so it is repeated as few times as possible
        while (i < (int)horizontalCut.size() || j < (int)verticalCut.size()) {
            if (j == (int)verticalCut.size() || (i < (int)horizontalCut.size() && horizontalCut[i] >= verticalCut[j])) {
                cost += horizontalCut[i++] * vPieces;   // a horizontal line crosses every vertical strip
                hPieces++;
            } else {
                cost += verticalCut[j++] * hPieces;
                vPieces++;
            }
        }
        return cost;
    }
};
// ---- tests ----
int memo[6][6][6][6];
int rect(int r1, int r2, int c1, int c2, vector<int> &H, vector<int> &V) {   // rows r1..r2-1, cols c1..c2-1
    if (r2 - r1 == 1 && c2 - c1 == 1) return 0;
    int &res = memo[r1][r2][c1][c2]; if (res >= 0) return res; res = INT_MAX;
    for (int r = r1 + 1; r < r2; r++) res = min(res, H[r - 1] + rect(r1, r, c1, c2, H, V) + rect(r, r2, c1, c2, H, V));
    for (int c = c1 + 1; c < c2; c++) res = min(res, V[c - 1] + rect(r1, r2, c1, c, H, V) + rect(r1, r2, c, c2, H, V));
    return res;
}
int main() {
    bool ok = true;
    { vector<int> h{1,3}, v{5}; ok &= Solution().minimumCost(3, 2, h, v) == 13; }
    { vector<int> h{7}, v{4}; ok &= Solution().minimumCost(2, 2, h, v) == 15; }
    mt19937 rng(3218);
    for (int it = 0; it < 300 && ok; it++) {
        int m = 1 + rng() % 5, n = 1 + rng() % 5; vector<int> h(m - 1), v(n - 1);
        for (auto &x : h) x = 1 + rng() % 9;
        for (auto &x : v) x = 1 + rng() % 9;
        memset(memo, -1, sizeof memo); int b = rect(0, m, 0, n, h, v);
        if (Solution().minimumCost(m, n, h, v) != b) ok = false;
    }
    cout << (ok ? "OK 3218" : "FAIL 3218") << endl;
}
