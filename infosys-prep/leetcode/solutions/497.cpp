// LC 497 Random Point in Non-overlapping Rectangles
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>> rects;
    vector<long long> pre;          // pre[i] = number of integer points in rects[0..i]
    mt19937_64 rng{random_device{}()};
public:
    Solution(vector<vector<int>>& rects) : rects(rects) {
        long long total = 0;
        for (auto& r : rects) {
            total += (long long)(r[2] - r[0] + 1) * (r[3] - r[1] + 1);   // include the border
            pre.push_back(total);
        }
    }

    vector<int> pick() {
        long long k = rng() % pre.back();                               // uniform point number
        int i = upper_bound(pre.begin(), pre.end(), k) - pre.begin();  // rectangle holding it
        long long off = k - (i ? pre[i - 1] : 0);
        auto& r = rects[i];
        int w = r[2] - r[0] + 1;
        return {r[0] + (int)(off % w), r[1] + (int)(off / w)};
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto inside = [](const vector<vector<int>>& rs, const vector<int>& p) {
        for (auto& r : rs) if (r[0] <= p[0] && p[0] <= r[2] && r[1] <= p[1] && p[1] <= r[3]) return true;
        return false;
    };
    {
        vector<vector<int>> rs = {{-2,-2,1,1},{2,2,4,6}};
        Solution sol(rs);
        for (int t = 0; t < 5; t++) if (!inside(rs, sol.pick())) { ok = false; cout << "FAIL 497 ex1 point outside\n"; }
    }
    // frequency check: every integer point should be picked about equally often
    {
        vector<vector<int>> rs = {{0,0,1,1},{3,0,5,0},{10,10,10,12}};   // 4 + 3 + 3 = 10 points
        Solution sol(rs);
        map<pair<int,int>, int> cnt; int T = 200000;
        for (int t = 0; t < T; t++) { auto p = sol.pick(); if (!inside(rs, p)) { ok = false; break; } cnt[{p[0], p[1]}]++; }
        if ((int)cnt.size() != 10) ok = false;
        for (auto& [p, c] : cnt) if (abs(c - T / 10) > T / 100) ok = false;   // within 10% of 20000
        if (!ok) cout << "FAIL 497 frequency\n";
    }
    if (ok) cout << "OK 497\n";
}
