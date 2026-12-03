// LC 1792 Maximum Average Pass Ratio
#include <bits/stdc++.h>
using namespace std;
class Solution {
    static double gain(int p, int t) { return (double)(p + 1) / (t + 1) - (double)p / t; }   // effect of one more passer
public:
    double maxAverageRatio(vector<vector<int>>& classes, int extraStudents) {
        priority_queue<tuple<double, int, int>> pq;    // (gain of adding one student, pass, total)
        for (auto& c : classes) pq.push({gain(c[0], c[1]), c[0], c[1]});
        while (extraStudents--) {                      // each student goes where it helps most right now
            auto [g, p, t] = pq.top(); pq.pop();
            pq.push({gain(p + 1, t + 1), p + 1, t + 1});   // gains shrink as a class grows
        }
        double sum = 0;
        while (!pq.empty()) { auto [g, p, t] = pq.top(); pq.pop(); sum += (double)p / t; }
        return sum / classes.size();
    }
};
// ---- tests ----
double brute(const vector<vector<int>>& c, int e) {   // try every distribution of e students
    int n = c.size(); double best = 0;
    function<void(int,int,double)> go = [&](int i, int left, double s) {
        if (i == n - 1) { best = max(best, s + (double)(c[i][0] + left) / (c[i][1] + left)); return; }
        for (int k = 0; k <= left; k++) go(i + 1, left - k, s + (double)(c[i][0] + k) / (c[i][1] + k));
    };
    go(0, e, 0); return best / n;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{1,2},{3,5},{2,2}}; ok &= fabs(Solution().maxAverageRatio(c, 2) - 0.78333) < 1e-5; }
    { vector<vector<int>> c{{2,4},{3,9},{4,5},{2,10}}; ok &= fabs(Solution().maxAverageRatio(c, 4) - 0.53485) < 1e-5; }
    mt19937 rng(131);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 4, e = 1 + rng() % 6; vector<vector<int>> c(n);
        for (auto& v : c) { int t = 1 + rng() % 8; v = {1 + (int)(rng() % t), t}; }
        if (fabs(Solution().maxAverageRatio(c, e) - brute(c, e)) > 1e-9) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 1792" : "FAIL 1792") << "\n";
}
