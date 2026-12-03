// LC 391 Perfect Rectangle
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        long long area = 0;
        int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
        set<pair<int,int>> odd;                       // corners seen an odd number of times
        for (auto& r : rectangles) {
            int x1 = r[0], y1 = r[1], x2 = r[2], y2 = r[3];
            area += (long long)(x2 - x1) * (y2 - y1);
            minX = min(minX, x1); minY = min(minY, y1); maxX = max(maxX, x2); maxY = max(maxY, y2);
            for (auto p : {make_pair(x1, y1), make_pair(x1, y2), make_pair(x2, y1), make_pair(x2, y2)}) {
                if (!odd.insert(p).second) odd.erase(p);   // toggle
            }
        }
        // inner corners of an exact tiling meet 2 or 4 times and cancel;
        // only the 4 outer corners survive, and the areas must add up exactly (no overlap, no gap)
        if (area != (long long)(maxX - minX) * (maxY - minY)) return false;
        set<pair<int,int>> outer = {{minX, minY}, {minX, maxY}, {maxX, minY}, {maxX, maxY}};
        return odd == outer;
    }
};
// ---- tests ----
bool brute(vector<vector<int>>& rs) {   // paint unit cells and check every cell of the bounding box exactly once
    int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
    for (auto& r : rs) { minX = min(minX, r[0]); minY = min(minY, r[1]); maxX = max(maxX, r[2]); maxY = max(maxY, r[3]); }
    map<pair<int,int>, int> c;
    for (auto& r : rs) for (int x = r[0]; x < r[2]; x++) for (int y = r[1]; y < r[3]; y++) c[{x, y}]++;
    for (int x = minX; x < maxX; x++) for (int y = minY; y < maxY; y++) if (c[{x, y}] != 1) return false;
    return true;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{1,1,3,3},{3,1,4,2},{3,2,4,4},{1,3,2,4},{2,3,3,4}}; ok &= Solution().isRectangleCover(r) == true; }
    { vector<vector<int>> r{{1,1,2,3},{1,3,2,4},{3,1,4,2},{3,2,4,4}}; ok &= Solution().isRectangleCover(r) == false; }
    { vector<vector<int>> r{{1,1,3,3},{3,1,4,2},{1,3,2,4},{2,2,4,4}}; ok &= Solution().isRectangleCover(r) == false; }
    mt19937 rng(173);
    int trues = 0;
    for (int it = 0; it < 600 && ok; it++) {
        vector<vector<int>> r;
        if (rng() % 2) {   // cut a box into a guillotine tiling, then maybe perturb one piece
            vector<array<int,4>> st{{0, 0, 1 + (int)(rng() % 5), 1 + (int)(rng() % 5)}};
            while (!st.empty()) {
                auto b = st.back(); st.pop_back();
                bool cutX = b[2] - b[0] > 1 && rng() % 3, cutY = b[3] - b[1] > 1 && rng() % 3;
                if (cutX) { int m = b[0] + 1 + rng() % (b[2] - b[0] - 1); st.push_back({b[0], b[1], m, b[3]}); st.push_back({m, b[1], b[2], b[3]}); }
                else if (cutY) { int m = b[1] + 1 + rng() % (b[3] - b[1] - 1); st.push_back({b[0], b[1], b[2], m}); st.push_back({b[0], m, b[2], b[3]}); }
                else r.push_back({b[0], b[1], b[2], b[3]});
            }
            if (rng() % 2) { int k = rng() % r.size(); int t = rng() % 4; r[k][t] += (t < 2 ? -1 : 1) * (int)(rng() % 2); if (rng() % 3 == 0) r.push_back(r[k]); }
        } else {
            int k = 1 + rng() % 4;
            for (int i = 0; i < k; i++) { int x = rng() % 4, y = rng() % 4; r.push_back({x, y, x + 1 + (int)(rng() % 3), y + 1 + (int)(rng() % 3)}); }
        }
        bool want = brute(r); trues += want;
        if (Solution().isRectangleCover(r) != want) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 391" : "FAIL 391") << " (true cases " << trues << ")\n";
}
