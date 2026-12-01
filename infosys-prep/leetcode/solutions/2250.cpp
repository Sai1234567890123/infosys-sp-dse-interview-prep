// LC 2250 Count Number of Rectangles Containing Each Point
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countRectangles(vector<vector<int>>& rectangles, vector<vector<int>>& points) {
        // heights are only 1..100: bucket the lengths by height, sorted
        vector<vector<int>> byH(101);
        for (auto& r : rectangles) byH[r[1]].push_back(r[0]);
        for (auto& v : byH) sort(v.begin(), v.end());
        vector<int> res;
        for (auto& p : points) {
            int x = p[0], y = p[1], cnt = 0;
            for (int h = y; h <= 100; h++)             // only rectangles tall enough
                cnt += byH[h].end() - lower_bound(byH[h].begin(), byH[h].end(), x); // with length >= x
            res.push_back(cnt);
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    mt19937 rng(8);
    auto chk = [&](vector<vector<int>> r, vector<vector<int>> p, vector<int> e) { if (Solution().countRectangles(r, p) != e) ok = false, cout << "FAIL 2250 ex\n"; };
    chk({{1,2},{2,3},{2,5}}, {{2,1},{1,4}}, {2,1}); chk({{1,1},{2,2},{3,3}}, {{1,3},{1,1}}, {1,3});
    for (int t = 0; t < 300; t++) {
        vector<vector<int>> r, p; int a = rng()%8+1, b = rng()%8+1;
        for (int i = 0; i < a; i++) r.push_back({(int)(rng()%10+1), (int)(rng()%100+1)});
        for (int i = 0; i < b; i++) p.push_back({(int)(rng()%10+1), (int)(rng()%100+1)});
        vector<int> e; for (auto& q : p) { int c = 0; for (auto& x : r) c += q[0] <= x[0] && q[1] <= x[1]; e.push_back(c); }
        if (Solution().countRectangles(r, p) != e) { ok = false; cout << "FAIL 2250 brute\n"; break; }
    }
    if (ok) cout << "OK 2250\n";
}
