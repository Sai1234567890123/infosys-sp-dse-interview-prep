// LC 3531 Count Covered Buildings
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int countCoveredBuildings(int n, vector<vector<int>>& buildings) {
        // for every row x: smallest and largest y; for every column y: smallest and largest x
        vector<int> minY(n + 1, INT_MAX), maxY(n + 1, INT_MIN), minX(n + 1, INT_MAX), maxX(n + 1, INT_MIN);
        for (auto& b : buildings) {
            int x = b[0], y = b[1];
            minY[x] = min(minY[x], y); maxY[x] = max(maxY[x], y);
            minX[y] = min(minX[y], x); maxX[y] = max(maxX[y], x);
        }
        int cnt = 0;
        for (auto& b : buildings) {
            int x = b[0], y = b[1];
            // covered = not an end point of its row AND not an end point of its column
            if (minY[x] < y && y < maxY[x] && minX[y] < x && x < maxX[y]) cnt++;
        }
        return cnt;
    }
};
// ---- tests ----
int brute(int n, vector<vector<int>>& b) {
    int c = 0;
    for (auto& p : b) {
        bool l = 0, r = 0, u = 0, d = 0;
        for (auto& q : b) {
            if (q[0] == p[0] && q[1] < p[1]) l = 1;
            if (q[0] == p[0] && q[1] > p[1]) r = 1;
            if (q[1] == p[1] && q[0] < p[0]) u = 1;
            if (q[1] == p[1] && q[0] > p[0]) d = 1;
        }
        c += l && r && u && d;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> b{{1,2},{2,2},{3,2},{2,1},{2,3}}; ok &= Solution().countCoveredBuildings(3, b) == 1; }
    { vector<vector<int>> b{{1,1},{1,2},{2,1},{2,2}}; ok &= Solution().countCoveredBuildings(3, b) == 0; }
    { vector<vector<int>> b{{1,3},{3,2},{3,3},{3,5},{5,3}}; ok &= Solution().countCoveredBuildings(5, b) == 1; }
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 5; vector<vector<int>> b;
        for (int x = 1; x <= n; x++) for (int y = 1; y <= n; y++) if (rng() % 2) b.push_back({x, y});
        if (b.empty()) continue;
        if (Solution().countCoveredBuildings(n, b) != brute(n, b)) ok = false;
    }
    cout << (ok ? "OK 3531" : "FAIL 3531") << "\n";
}
