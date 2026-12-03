// LC 435 Non-overlapping Intervals
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        // keep the max number of non-overlapping intervals = activity selection by earliest end
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        int kept = 0;
        int lastEnd = INT_MIN;
        for (auto &iv : intervals) {
            if (iv[0] >= lastEnd) {     // touching at a point is allowed
                kept++;
                lastEnd = iv[1];
            }
        }
        return (int)intervals.size() - kept;
    }
};
// ---- tests ----
int brute(vector<vector<int>> v) {
    int n = v.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<vector<int>> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(v[i]);
        sort(s.begin(), s.end()); bool good = true; for (size_t i = 1; i < s.size(); i++) if (s[i][0] < s[i - 1][1]) good = false;
        if (good) best = max(best, (int)s.size());
    }
    return n - best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> a{{1,2},{2,3},{3,4},{1,3}}; ok &= Solution().eraseOverlapIntervals(a) == 1; }
    { vector<vector<int>> a{{1,2},{1,2},{1,2}}; ok &= Solution().eraseOverlapIntervals(a) == 2; }
    { vector<vector<int>> a{{1,2},{2,3}}; ok &= Solution().eraseOverlapIntervals(a) == 0; }
    mt19937 rng(435);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 9; vector<vector<int>> a(n); for (auto &x : a) { int s = (int)(rng() % 15) - 5; x = {s, s + 1 + (int)(rng() % 5)}; }
        int exp = brute(a); if (Solution().eraseOverlapIntervals(a) != exp) ok = false;
    }
    cout << (ok ? "OK 435" : "FAIL 435") << "\n";
}
