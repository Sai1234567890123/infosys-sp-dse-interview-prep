// LC 2589 Minimum Time to Complete All Tasks
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMinimumTime(vector<vector<int>>& tasks) {
        sort(tasks.begin(), tasks.end(), [](const vector<int>& a, const vector<int>& b) { return a[1] < b[1]; });
        vector<char> on(2001, 0);                     // on[t] = computer runs at second t
        int total = 0;
        for (auto& t : tasks) {                       // by increasing end time
            int s = t[0], e = t[1], need = t[2];
            for (int x = s; x <= e; x++) need -= on[x];   // seconds already on inside the range are free
            for (int x = e; x >= s && need > 0; x--)      // switch on the latest free seconds:
                if (!on[x]) { on[x] = 1; need--; total++; }   // they are most likely to help later tasks
        }
        return total;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& tasks, int T) {
    int best = INT_MAX;
    for (int m = 0; m < (1 << T); m++) {
        bool ok = true;
        for (auto &t : tasks) { int c = 0; for (int x = t[0]; x <= t[1]; x++) c += m >> (x - 1) & 1; if (c < t[2]) { ok = false; break; } }
        if (ok) best = min(best, __builtin_popcount(m));
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> t{{2,3,1},{4,5,1},{1,5,2}}; ok &= Solution().findMinimumTime(t) == 2; }
    { vector<vector<int>> t{{1,3,2},{2,5,3},{5,6,2}}; ok &= Solution().findMinimumTime(t) == 4; }
    if (!ok) { cout << "FAIL 2589 examples\n"; return 0; }
    mt19937 rng(61);
    for (int it = 0; it < 500; it++) {
        int T = 1 + rng() % 10, n = 1 + rng() % 6; vector<vector<int>> t(n);
        for (auto &v : t) { int a = 1 + rng() % T, b = 1 + rng() % T; if (a > b) swap(a, b); int d = 1 + rng() % (b - a + 1); v = {a, b, d}; }
        vector<vector<int>> t2 = t;
        if (Solution().findMinimumTime(t2) != brute(t, T)) { cout << "FAIL 2589 brute\n"; return 0; }
    }
    cout << "OK 2589\n";
}
