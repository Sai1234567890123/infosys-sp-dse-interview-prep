// LC 554 Brick Wall
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int leastBricks(vector<vector<int>>& wall) {
        unordered_map<long long, int> edges;     // position -> rows with a brick edge there
        int best = 0;
        for (auto& row : wall) {
            long long pos = 0;
            for (int k = 0; k + 1 < (int)row.size(); k++) {   // skip the wall's right edge
                pos += row[k];
                best = max(best, ++edges[pos]);
            }
        }
        return (int)wall.size() - best;          // rows without an edge at the best line are crossed
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,2,2,1},{3,1,2},{1,3,2},{2,4},{3,1,2},{1,3,1,1}};
    ok &= sol.leastBricks(a) == 2;
    vector<vector<int>> b = {{1},{1},{1}};
    ok &= sol.leastBricks(b) == 3;
    mt19937 rng(11);
    for (int t = 0; t < 300 && ok; t++) {
        int W = rng() % 8 + 1, n = rng() % 6 + 1; vector<vector<int>> g(n);
        for (auto& r : g) { int left = W; while (left) { int w = rng() % left + 1; r.push_back(w); left -= w; } }
        int br = n;
        for (int x = 1; x < W; x++) { int c = 0; for (auto& r : g) { int p = 0; bool edge = false; for (int w : r) { p += w; if (p == x) edge = true; } c += !edge; } br = min(br, c); }
        if (sol.leastBricks(g) != br) ok = false;
    }
    puts(ok ? "OK 554" : "FAIL 554");
}
