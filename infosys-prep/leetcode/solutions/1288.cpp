// LC 1288 Remove Covered Intervals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int removeCoveredIntervals(vector<vector<int>>& intervals) {
        // start ascending; for equal starts, the longer interval first (it covers the shorter)
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? a[0] < b[0] : a[1] > b[1];
        });
        int remain = 0, maxEnd = -1;
        for (auto& iv : intervals) {
            // every earlier interval starts no later; it covers this one iff its end reaches this end
            if (iv[1] > maxEnd) { remain++; maxEnd = iv[1]; }
        }
        return remain;
    }
};
// ---- tests ----
int brute(vector<vector<int>> v) {
    int c = 0;
    for (size_t i = 0; i < v.size(); i++) {
        bool cov = false;
        for (size_t j = 0; j < v.size(); j++) if (i != j && v[j][0] <= v[i][0] && v[i][1] <= v[j][1]) cov = true;
        c += !cov;
    }
    return c;
}
int main() {
    bool ok = true;
    { vector<vector<int>> v{{1,4},{3,6},{2,8}}; ok &= Solution().removeCoveredIntervals(v) == 2; }
    { vector<vector<int>> v{{1,4},{2,3}}; ok &= Solution().removeCoveredIntervals(v) == 1; }
    mt19937 rng(139);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; set<pair<int,int>> s;
        while ((int)s.size() < n) { int a = rng() % 10, b = rng() % 10; if (a != b) s.insert({min(a, b), max(a, b)}); }
        vector<vector<int>> v; for (auto& p : s) v.push_back({p.first, p.second});
        shuffle(v.begin(), v.end(), rng);
        int b = brute(v);
        if (Solution().removeCoveredIntervals(v) != b) ok = false;
    }
    cout << (ok ? "OK 1288" : "FAIL 1288") << "\n";
}
