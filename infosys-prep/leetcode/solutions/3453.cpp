// LC 3453 Separate Squares I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    double separateSquares(vector<vector<int>>& squares) {
        // Sweep upward: area below a line grows at rate = sum of side lengths of squares the line cuts.
        vector<pair<long long, long long>> ev;               // (y, change in rate)
        double total = 0;
        for (auto &s : squares) {
            long long y = s[1], l = s[2];
            ev.push_back({y, l});                            // square starts adding width l
            ev.push_back({y + l, -l});                       // and stops at its top
            total += (double)l * l;
        }
        sort(ev.begin(), ev.end());
        double half = total / 2, below = 0;                  // area below current sweep y
        long long rate = 0;
        for (size_t i = 0; i < ev.size(); i++) {
            if (i > 0 && ev[i].first > ev[i-1].first) {
                double dy = ev[i].first - ev[i-1].first;
                if (below + rate * dy >= half)               // the half point is inside this strip
                    return ev[i-1].first + (half - below) / rate;
                below += rate * dy;
            }
            rate += ev[i].second;
        }
        return ev.back().first;                              // not reached (whole area is above the last top)
    }
};
// ---- tests ----
double bs(vector<vector<int>>& sq) {   // brute: binary search on y
    double tot = 0; for (auto &s : sq) tot += (double)s[2] * s[2];
    double lo = 0, hi = 3e9;
    for (int it = 0; it < 200; it++) {
        double mid = (lo + hi) / 2, below = 0;
        for (auto &s : sq) below += (double)s[2] * min((double)s[2], max(0.0, mid - s[1]));
        if (below >= tot / 2) hi = mid; else lo = mid;
    }
    return hi;
}
int main() {
    bool ok = true;
    vector<vector<int>> a{{0,0,1},{2,2,1}}, b{{0,0,2},{1,1,1}};
    ok &= fabs(Solution().separateSquares(a) - 1.0) < 1e-5;
    ok &= fabs(Solution().separateSquares(b) - 7.0 / 6) < 1e-5;
    mt19937 rng(3);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 6; vector<vector<int>> sq(n);
        for (auto &s : sq) s = {(int)(rng() % 10), (int)(rng() % 10), 1 + (int)(rng() % 6)};
        if (fabs(Solution().separateSquares(sq) - bs(sq)) > 1e-5) ok = false;
    }
    cout << (ok ? "OK 3453" : "FAIL 3453") << "\n";
}
