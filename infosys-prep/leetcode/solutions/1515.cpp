// LC 1515 Best Position for a Service Centre
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<vector<int>>* pts;
    double total(double x, double y) {                 // sum of Euclidean distances
        double s = 0;
        for (auto& p : *pts) s += hypot(x - p[0], y - p[1]);
        return s;
    }
    // best value over y for a fixed x: the function is convex in y, so ternary search works
    double bestForX(double x) {
        double lo = 0, hi = 100;
        for (int it = 0; it < 80; it++) {
            double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
            if (total(x, m1) < total(x, m2)) hi = m2; else lo = m1;
        }
        return total(x, (lo + hi) / 2);
    }
public:
    double getMinDistSum(vector<vector<int>>& positions) {
        pts = &positions;
        // g(x) = min over y of total(x, y) is convex too (minimum of a jointly convex function),
        // so an outer ternary search over x is valid
        double lo = 0, hi = 100;
        for (int it = 0; it < 80; it++) {
            double m1 = lo + (hi - lo) / 3, m2 = hi - (hi - lo) / 3;
            if (bestForX(m1) < bestForX(m2)) hi = m2; else lo = m1;
        }
        return bestForX((lo + hi) / 2);
    }
};
// ---- tests ----
double bruteF(vector<vector<int>>& P, double x, double y) { double s = 0; for (auto& p : P) s += hypot(x - p[0], y - p[1]); return s; }
double brute(vector<vector<int>>& P) {   // multi-scale grid search
    double bx = 0, by = 0, best = 1e18;
    for (double x = 0; x <= 10; x += 0.5) for (double y = 0; y <= 10; y += 0.5) { double v = bruteF(P, x, y); if (v < best) { best = v; bx = x; by = y; } }
    for (double step = 0.05, rad = 0.5; step > 1e-7; rad = step * 2, step /= 10) {
        double cx = bx, cy = by;
        for (double x = cx - rad; x <= cx + rad; x += step) for (double y = cy - rad; y <= cy + rad; y += step) { double v = bruteF(P, x, y); if (v < best) { best = v; bx = x; by = y; } }
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> p1 = {{0,1},{1,0},{1,2},{2,1}}, p2 = {{1,1},{3,3}};
    if (fabs(Solution().getMinDistSum(p1) - 4.0) > 1e-5) { ok = false; cout << "FAIL 1515 ex1\n"; }
    if (fabs(Solution().getMinDistSum(p2) - 2.82843) > 1e-5) { ok = false; cout << "FAIL 1515 ex2\n"; }
    mt19937 rng(1515);
    for (int it = 0; it < 100 && ok; it++) {
        int n = rng() % 6 + 1; vector<vector<int>> P(n); for (auto& p : P) p = {(int)(rng() % 11), (int)(rng() % 11)};
        double a = Solution().getMinDistSum(P), b = brute(P);
        if (fabs(a - b) > 1e-5) { ok = false; cout << "FAIL 1515 brute " << a << " " << b << "\n"; }
    }
    vector<vector<int>> big(50); for (auto& p : big) p = {(int)(rng() % 101), (int)(rng() % 101)};
    auto t0 = clock(); Solution().getMinDistSum(big); if (clock() - t0 > CLOCKS_PER_SEC) { ok = false; cout << "FAIL 1515 slow\n"; }
    if (ok) cout << "OK 1515\n";
}
