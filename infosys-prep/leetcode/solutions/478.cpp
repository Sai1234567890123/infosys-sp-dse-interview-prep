// LC 478 Generate Random Point in a Circle
#include <bits/stdc++.h>
using namespace std;
class Solution {
    double R, X, Y;
    mt19937_64 rng{random_device{}()};
    uniform_real_distribution<double> U{0.0, 1.0};
public:
    Solution(double radius, double x_center, double y_center) : R(radius), X(x_center), Y(y_center) {}

    vector<double> randPoint() {
        double r = R * sqrt(U(rng));          // sqrt: area grows like r^2, so P(dist <= r) must be (r/R)^2
        double theta = 2 * M_PI * U(rng);     // uniform angle
        return {X + r * cos(theta), Y + r * sin(theta)};
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    Solution s(1.0, 0.0, 0.0);
    int inner = 0, N = 200000;
    for (int i = 0; i < N; i++) {
        auto p = s.randPoint();
        double d = p[0] * p[0] + p[1] * p[1];
        if (d > 1.0 + 1e-9) ok = false;               // must lie inside the circle
        if (d <= 0.25) inner++;                       // inner circle radius 0.5 has 1/4 of the area
    }
    if (fabs((double)inner / N - 0.25) > 0.01) ok = false;   // uniformity check
    Solution t(5.0, 10.0, -3.0);
    for (int i = 0; i < 1000; i++) { auto p = t.randPoint(); if (hypot(p[0] - 10, p[1] + 3) > 5 + 1e-9) ok = false; }
    cout << (ok ? "OK 478" : "FAIL 478") << "\n";
}
