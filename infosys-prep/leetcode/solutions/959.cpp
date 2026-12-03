// LC 959 Regions Cut By Slashes
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> p;
    int regions;
    int find(int x) { while (p[x] != x) x = p[x] = p[p[x]]; return x; }
    void unite(int a, int b) { a = find(a); b = find(b); if (a != b) { p[a] = b; regions--; } }
public:
    int regionsBySlashes(vector<string>& grid) {
        int n = grid.size();
        // split every cell into 4 triangles: 0 = top, 1 = right, 2 = bottom, 3 = left
        p.resize(4 * n * n);
        iota(p.begin(), p.end(), 0);
        regions = 4 * n * n;
        auto id = [&](int r, int c, int k) { return 4 * (r * n + c) + k; };
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                char ch = grid[r][c];
                if (ch == ' ') { unite(id(r,c,0), id(r,c,1)); unite(id(r,c,1), id(r,c,2)); unite(id(r,c,2), id(r,c,3)); }
                else if (ch == '/') { unite(id(r,c,0), id(r,c,3)); unite(id(r,c,1), id(r,c,2)); }   // top-left | bottom-right
                else { unite(id(r,c,0), id(r,c,1)); unite(id(r,c,2), id(r,c,3)); }                 // '\': top-right | bottom-left
                if (r + 1 < n) unite(id(r,c,2), id(r + 1,c,0));   // bottom touches the top of the cell below
                if (c + 1 < n) unite(id(r,c,1), id(r,c + 1,3));   // right touches the left of the next cell
            }
        return regions;
    }
};
// ---- tests ----
int brute(vector<string>& g) {
    int n = g.size(), N = 3 * n;                      // 3x3 pixels per cell, flood fill
    vector<vector<int>> px(N, vector<int>(N, 0));
    for (int r = 0; r < n; r++) for (int c = 0; c < n; c++)
        for (int k = 0; k < 3; k++) {
            if (g[r][c] == '/') px[3 * r + k][3 * c + 2 - k] = 1;
            if (g[r][c] == '\\') px[3 * r + k][3 * c + k] = 1;
        }
    int cnt = 0;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (!px[i][j]) {
        cnt++; vector<pair<int,int>> st = {{i, j}}; px[i][j] = 1;
        while (!st.empty()) { auto [a, b] = st.back(); st.pop_back();
            int da[] = {1,-1,0,0}, db[] = {0,0,1,-1};
            for (int d = 0; d < 4; d++) { int x = a + da[d], y = b + db[d]; if (x >= 0 && x < N && y >= 0 && y < N && !px[x][y]) { px[x][y] = 1; st.push_back({x, y}); } } }
    }
    return cnt;
}
int main() {
    bool good = true;
    auto check = [&](vector<string> g, int exp) {
        int got = Solution().regionsBySlashes(g);
        if (got != exp) { good = false; printf("FAIL 959 got %d exp %d\n", got, exp); }
    };
    check({" /","/ "}, 2);
    check({" /","  "}, 1);
    check({"/\\","\\/"}, 5);
    mt19937 rng(48);
    const char opts[] = {' ', '/', '\\'};
    for (int t = 0; t < 400 && good; t++) {
        int n = 1 + rng() % 6;
        vector<string> g(n, string(n, ' '));
        for (auto& s : g) for (auto& ch : s) ch = opts[rng() % 3];
        check(g, brute(g));
    }
    if (good) puts("OK 959");
}
