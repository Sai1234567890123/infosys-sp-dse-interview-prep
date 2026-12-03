// LC 757 Set Intersection Size At Least Two
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int intersectionSizeTwo(vector<vector<int>>& intervals) {
        // by end ascending; for equal ends, the shorter interval (larger start) first
        sort(intervals.begin(), intervals.end(), [](const vector<int>& x, const vector<int>& y) {
            return x[1] != y[1] ? x[1] < y[1] : x[0] > y[0];
        });
        int ans = 0, a = -1, b = -1;             // the two largest chosen points, a < b
        for (auto& iv : intervals) {
            int s = iv[0], e = iv[1];
            if (s > b) {                         // no chosen point inside: take the two rightmost
                ans += 2; a = e - 1; b = e;
            } else if (s > a) {                  // only b inside: add e, rightmost helps later intervals most
                ans += 1; a = b; b = e;
            }                                    // else a and b are both inside already
        }
        return ans;
    }
};
// ---- tests ----
int brute(const vector<vector<int>>& iv, int R) {
    int best = INT_MAX;
    for (int m = 0; m < (1 << (R + 1)); m++) {
        bool good = true;
        for (auto& x : iv) {
            int c = 0; for (int p = x[0]; p <= x[1]; p++) c += m >> p & 1;
            if (c < 2) { good = false; break; }
        }
        if (good) best = min(best, __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> iv, int want, const char* tag) {
        int r = Solution().intersectionSizeTwo(iv);
        if (r != want) { ok = false; cout << "FAIL 757 " << tag << " got " << r << " want " << want << "\n"; }
    };
    chk({{1,3},{3,7},{8,9}}, 5, "ex1");
    chk({{1,3},{1,4},{2,5},{3,5}}, 3, "ex2");
    chk({{1,2},{2,3},{2,4},{4,5}}, 5, "ex3");
    mt19937 rng(103);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6, R = 10;
        vector<vector<int>> iv(n);
        for (auto& x : iv) { int s = rng() % R; int e = s + 1 + rng() % (R - s); x = {s, e}; }
        chk(iv, brute(iv, R), "brute");
    }
    cout << (ok ? "OK 757" : "FAIL 757") << "\n";
}
