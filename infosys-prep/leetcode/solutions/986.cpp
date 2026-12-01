// LC 986 Interval List Intersections
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> intervalIntersection(vector<vector<int>>& firstList, vector<vector<int>>& secondList) {
        vector<vector<int>> res;
        size_t i = 0, j = 0;
        while (i < firstList.size() && j < secondList.size()) {
            int lo = max(firstList[i][0], secondList[j][0]);
            int hi = min(firstList[i][1], secondList[j][1]);
            if (lo <= hi) res.push_back({lo, hi});            // overlap exists
            // the interval that ends first cannot meet anything further in the other list
            if (firstList[i][1] < secondList[j][1]) i++; else j++;
        }
        return res;
    }
};
// ---- tests ----
vector<vector<int>> gen(mt19937 &rng) {
    vector<vector<int>> v; int x = rng() % 3;
    int cnt = rng() % 5;
    for (int c = 0; c < cnt; c++) { int s = x, e = s + 1 + rng() % 4; v.push_back({s, e}); x = e + 1 + rng() % 3; }
    return v;
}
int main() {
    bool ok = true; Solution s;
    { vector<vector<int>> a{{0,2},{5,10},{13,23},{24,25}}, b{{1,5},{8,12},{15,24},{25,26}};
      if (s.intervalIntersection(a, b) != vector<vector<int>>{{1,2},{5,5},{8,10},{15,23},{24,24},{25,25}}) ok = false; }
    { vector<vector<int>> a{{1,3},{5,9}}, b{}; if (!s.intervalIntersection(a, b).empty()) ok = false; }
    mt19937 rng(19);
    for (int t = 0; t < 500 && ok; t++) {
        auto a = gen(rng), b = gen(rng); vector<vector<int>> e;
        for (auto &p : a) for (auto &q : b) { int lo = max(p[0], q[0]), hi = min(p[1], q[1]); if (lo <= hi) e.push_back({lo, hi}); }
        sort(e.begin(), e.end());
        if (s.intervalIntersection(a, b) != e) ok = false;
    }
    puts(ok ? "OK 986" : "FAIL 986");
}
