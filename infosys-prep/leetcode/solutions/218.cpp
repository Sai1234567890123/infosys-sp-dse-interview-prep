// LC 218 The Skyline Problem
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> getSkyline(vector<vector<int>>& buildings) {
        // events: (x, -h) for a building start, (x, h) for an end; sorting puts starts first
        // and taller starts first at the same x, so no fake key points appear
        vector<pair<int, int>> ev;
        for (auto& b : buildings) { ev.push_back({b[0], -b[2]}); ev.push_back({b[1], b[2]}); }
        sort(ev.begin(), ev.end());
        multiset<int> hs = {0};          // heights of buildings currently covering x (0 = ground)
        vector<vector<int>> res;
        int prev = 0;
        for (auto& [x, h] : ev) {
            if (h < 0) hs.insert(-h);
            else hs.erase(hs.find(h));
            int cur = *hs.rbegin();      // current max height
            if (cur != prev) {
                if (!res.empty() && res.back()[0] == x) res.back()[1] = cur;  // same x: keep the final height
                else res.push_back({x, cur});
                prev = cur;
            }
        }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>>& b) {
    int mx = 0; for (auto& v : b) mx = max(mx, v[1]);
    vector<vector<int>> res; int prev = 0;
    for (int x = 0; x <= mx; x++) {
        int h = 0; for (auto& v : b) if (v[0] <= x && x < v[1]) h = max(h, v[2]);
        if (h != prev) { res.push_back({x, h}); prev = h; }
    }
    return res;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> b = {{2,9,10},{3,7,15},{5,12,12},{15,20,10},{19,24,8}};
        vector<vector<int>> e = {{2,10},{3,15},{7,12},{12,0},{15,10},{20,8},{24,0}};
        if (Solution().getSkyline(b) != e) { ok = false; cout << "FAIL 218 ex1\n"; }
    }
    {
        vector<vector<int>> b = {{0,2,3},{2,5,3}}, e = {{0,3},{5,0}};
        if (Solution().getSkyline(b) != e) { ok = false; cout << "FAIL 218 ex2\n"; }
    }
    mt19937 rng(6);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 6 + 1; vector<vector<int>> b;
        for (int i = 0; i < n; i++) { int l = rng() % 10, r = l + 1 + rng() % 6; b.push_back({l, r, (int)(rng() % 5 + 1)}); }
        sort(b.begin(), b.end());
        if (brute(b) != Solution().getSkyline(b)) { ok = false; cout << "FAIL 218 brute\n"; }
    }
    if (ok) cout << "OK 218\n";
}
