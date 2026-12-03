// LC 630 Course Schedule III
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int scheduleCourse(vector<vector<int>>& courses) {
        // process courses by deadline so the chosen set can always run in this order
        sort(courses.begin(), courses.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        priority_queue<int> taken;              // durations of chosen courses (max on top)
        int time = 0;
        for (auto& c : courses) {
            taken.push(c[0]); time += c[0];     // try to take it
            if (time > c[1]) {                  // too late: drop the longest course so far
                time -= taken.top(); taken.pop();
            }
        }
        return taken.size();
    }
};
// ---- tests ----
int brute(vector<vector<int>> c) {
    int n = c.size(), best = 0;
    for (int m = 0; m < (1 << n); m++) {
        vector<vector<int>> s; for (int i = 0; i < n; i++) if (m >> i & 1) s.push_back(c[i]);
        sort(s.begin(), s.end(), [](auto& a, auto& b) { return a[1] < b[1]; });   // EDF is optimal for a fixed set
        int t = 0; bool f = true; for (auto& x : s) { t += x[0]; if (t > x[1]) f = false; }
        if (f) best = max(best, (int)s.size());
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> c{{100,200},{200,1300},{1000,1250},{2000,3200}}; ok &= Solution().scheduleCourse(c) == 3; }
    { vector<vector<int>> c{{1,2}}; ok &= Solution().scheduleCourse(c) == 1; }
    { vector<vector<int>> c{{3,2},{4,3}}; ok &= Solution().scheduleCourse(c) == 0; }
    mt19937 rng(11);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<vector<int>> c(n);
        for (auto& x : c) x = {1 + (int)(rng() % 6), 1 + (int)(rng() % 15)};
        auto c2 = c;
        if (Solution().scheduleCourse(c) != brute(c2)) ok = false;
    }
    cout << (ok ? "OK 630" : "FAIL 630") << "\n";
}
