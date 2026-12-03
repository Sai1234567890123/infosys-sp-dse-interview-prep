// LC 57 Insert Interval
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        vector<vector<int>> res;
        int i = 0, n = intervals.size();
        int s = newInterval[0], e = newInterval[1];
        while (i < n && intervals[i][1] < s) res.push_back(intervals[i++]);   // ends before new one starts
        while (i < n && intervals[i][0] <= e) {                               // overlaps: absorb into [s, e]
            s = min(s, intervals[i][0]);
            e = max(e, intervals[i][1]);
            i++;
        }
        res.push_back({s, e});
        while (i < n) res.push_back(intervals[i++]);                          // starts after new one ends
        return res;
    }
};
// ---- tests ----
vector<vector<int>> brute(vector<vector<int>> v, vector<int> x) {
    v.push_back(x); sort(v.begin(), v.end()); vector<vector<int>> r;
    for (auto& a : v) { if (!r.empty() && a[0] <= r.back()[1]) r.back()[1] = max(r.back()[1], a[1]); else r.push_back(a); }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,3},{6,9}}; vector<int> x{2,5}; ok &= Solution().insert(a, x) == vector<vector<int>>({{1,5},{6,9}}); }
    { vector<vector<int>> a{{1,2},{3,5},{6,7},{8,10},{12,16}}; vector<int> x{4,8}; ok &= Solution().insert(a, x) == vector<vector<int>>({{1,2},{3,10},{12,16}}); }
    if (!ok) cout << "FAIL 57 examples\n";
    mt19937 rng(57);
    for (int it = 0; it < 500 && ok; it++) {
        vector<vector<int>> a; int p = rng() % 3;
        int cnt = rng() % 5;
        for (int k = 0; k < cnt; k++) { int s = p, e = s + rng() % 3; a.push_back({s, e}); p = e + 1 + rng() % 3; }
        int s = rng() % 20, e = s + rng() % 6; vector<int> x{s, e};
        if (Solution().insert(a, x) != brute(a, x)) { ok = false; cout << "FAIL 57 brute\n"; }
    }
    cout << (ok ? "OK 57" : "FAIL 57") << "\n";
}
