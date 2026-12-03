// LC 3235 Check if the Rectangle Corner Is Reachable
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool canReachCorner(int xCorner, int yCorner, vector<vector<int>>& circles) {
        long long X = xCorner, Y = yCorner;
        int n = circles.size();
        auto inCircle = [&](int i, long long px, long long py) {         // point inside or on circle i
            long long dx = circles[i][0] - px, dy = circles[i][1] - py, r = circles[i][2];
            return dx * dx + dy * dy <= r * r;
        };
        // circle touches the top edge or the left edge of the rectangle (centres are always > 0)
        auto touchesTopLeft = [&](int i) {
            long long x = circles[i][0], y = circles[i][1], r = circles[i][2];
            return (x <= X && llabs(y - Y) <= r) || (y <= Y && x <= r) || (y > Y && inCircle(i, 0, Y));
        };
        // circle touches the bottom edge or the right edge
        auto touchesBottomRight = [&](int i) {
            long long x = circles[i][0], y = circles[i][1], r = circles[i][2];
            return (y <= Y && llabs(x - X) <= r) || (x <= X && y <= r) || (x > X && inCircle(i, X, 0));
        };
        // two circles block together only if they overlap at a point inside the rectangle;
        // the point dividing the centre segment in ratio r1:r2 lies in both circles when they meet
        auto linked = [&](int i, int j) {
            long long x1 = circles[i][0], y1 = circles[i][1], r1 = circles[i][2];
            long long x2 = circles[j][0], y2 = circles[j][1], r2 = circles[j][2];
            long long dx = x1 - x2, dy = y1 - y2;
            if (dx * dx + dy * dy > (r1 + r2) * (r1 + r2)) return false;   // circles do not meet
            return x1 * r2 + x2 * r1 < (r1 + r2) * X && y1 * r2 + y2 * r1 < (r1 + r2) * Y;
        };
        for (int i = 0; i < n; i++)
            if (inCircle(i, 0, 0) || inCircle(i, X, Y)) return false;   // a corner itself is blocked
        // BFS over circles: a chain from the top/left side to the bottom/right side cuts every path
        vector<bool> seen(n, false);
        for (int s = 0; s < n; s++) {
            if (seen[s] || !touchesTopLeft(s)) continue;
            queue<int> q; q.push(s); seen[s] = true;
            while (!q.empty()) {
                int i = q.front(); q.pop();
                if (touchesBottomRight(i)) return false;
                for (int j = 0; j < n; j++)
                    if (!seen[j] && linked(i, j)) { seen[j] = true; q.push(j); }
            }
        }
        return true;
    }
};
// ---- tests ----
// raster brute force: walk a fine grid of points strictly inside the rectangle that are outside every circle.
// Only used on cases that are not close to tangent (checked with a safety margin), where the raster is exact enough.
int bruteRaster(int X, int Y, const vector<vector<int>>& c) {   // 1 true, 0 false, -1 skipped (near-degenerate)
    const double M = 0.12;
    for (auto& a : c) {
        double x = a[0], y = a[1], r = a[2];
        for (auto [px, py] : vector<pair<double,double>>{{0,0},{(double)X,(double)Y},{0,(double)Y},{(double)X,0}}) if (fabs(hypot(x - px, y - py) - r) < M) return -1;
        if (fabs(x - r) < M || fabs(fabs(x - X) - r) < M || fabs(y - r) < M || fabs(fabs(y - Y) - r) < M) return -1;
        for (auto& b : c) if (&a != &b) {
            double d = hypot(a[0] - b[0], a[1] - b[1]);
            if (fabs(d - (a[2] + b[2])) < M || fabs(d - fabs(a[2] - b[2])) < M) return -1;
            if (d < a[2] + b[2] && d > fabs(a[2] - b[2])) {   // intersection points must not sit near the border
                double r1 = a[2], r2 = b[2], l = (r1 * r1 - r2 * r2 + d * d) / (2 * d), h = sqrt(max(0.0, r1 * r1 - l * l));
                double mx = a[0] + l * (b[0] - a[0]) / d, my = a[1] + l * (b[1] - a[1]) / d;
                for (int sgn : {-1, 1}) { double ix = mx + sgn * h * -(b[1] - a[1]) / d, iy = my + sgn * h * (b[0] - a[0]) / d;
                    if (fabs(ix) < M || fabs(ix - X) < M || fabs(iy) < M || fabs(iy - Y) < M) return -1; }
            }
        }
    }
    const int S = 40; int W = X * S, H = Y * S;
    auto freeP = [&](int i, int j) { double px = (double)i / S, py = (double)j / S; for (auto& a : c) if (hypot(px - a[0], py - a[1]) <= a[2]) return false; return true; };
    vector<vector<char>> vis(W + 1, vector<char>(H + 1, 0));
    if (!freeP(1, 1) || !freeP(W - 1, H - 1)) return 0;
    queue<pair<int,int>> q; q.push({1, 1}); vis[1][1] = 1;
    while (!q.empty()) { auto [i, j] = q.front(); q.pop(); if (i == W - 1 && j == H - 1) return 1;
        int di[4] = {1,-1,0,0}, dj[4] = {0,0,1,-1};
        for (int k = 0; k < 4; k++) { int ni = i + di[k], nj = j + dj[k]; if (ni >= 1 && ni <= W - 1 && nj >= 1 && nj <= H - 1 && !vis[ni][nj] && freeP(ni, nj)) { vis[ni][nj] = 1; q.push({ni, nj}); } } }
    return 0;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{2,1,1}}; ok &= Solution().canReachCorner(3, 4, c) == true; }
    { vector<vector<int>> c{{1,1,2}}; ok &= Solution().canReachCorner(3, 3, c) == false; }
    { vector<vector<int>> c{{2,1,1},{1,2,1}}; ok &= Solution().canReachCorner(3, 3, c) == false; }
    { vector<vector<int>> c{{5,5,1}}; ok &= Solution().canReachCorner(4, 4, c) == true; }
    mt19937 rng(32);   // centres may lie outside the rectangle, so overlaps outside it get tested too
    int tested = 0;
    for (int it = 0; it < 20000 && ok && tested < 600; it++) {
        int X = 3 + rng() % 4, Y = 3 + rng() % 4; int cnt = 1 + rng() % 5;
        vector<vector<int>> c(cnt); for (auto& a : c) a = {1 + (int)(rng() % 12), 1 + (int)(rng() % 12), 1 + (int)(rng() % 5)};
        int b = bruteRaster(X, Y, c); if (b < 0) continue; tested++;
        if (Solution().canReachCorner(X, Y, c) != (b == 1)) { ok = false; cout << X << " " << Y << ":"; for (auto& a : c) cout << " (" << a[0] << "," << a[1] << "," << a[2] << ")"; cout << "\n"; }
    }
    cout << "raster cases " << tested << "\n";
    cout << (ok ? "OK 3235" : "FAIL 3235") << "\n";
}
