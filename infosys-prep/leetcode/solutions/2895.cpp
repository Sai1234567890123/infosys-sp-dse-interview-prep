// LC 2895 Minimum Processing Time
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minProcessingTime(vector<int>& processorTime, vector<int>& tasks) {
        sort(processorTime.begin(), processorTime.end());          // earliest processor first
        sort(tasks.begin(), tasks.end(), greater<int>());          // longest tasks first
        int ans = 0;
        for (int i = 0; i < (int)processorTime.size(); i++)
            // processor i gets tasks 4i..4i+3; its finish time is start + longest of them = tasks[4i]
            ans = max(ans, processorTime[i] + tasks[4 * i]);
        return ans;
    }
};
// ---- tests ----
int brute(vector<int> p, vector<int> t) {
    // try every assignment of tasks into groups of 4 (n <= 2) via permutations
    sort(t.begin(), t.end()); int best = INT_MAX;
    do {
        int mx = 0;
        for (int i = 0; i < (int)p.size(); i++) { int g = 0; for (int k = 0; k < 4; k++) g = max(g, t[4 * i + k]); mx = max(mx, p[i] + g); }
        best = min(best, mx);
    } while (next_permutation(t.begin(), t.end()));
    return best;
}
int main() {
    bool ok = true;
    { vector<int> p{8,10}, t{2,2,3,1,8,7,4,5}; ok &= Solution().minProcessingTime(p, t) == 16; }
    { vector<int> p{10,20}, t{2,3,1,2,5,8,4,3}; ok &= Solution().minProcessingTime(p, t) == 23; }
    mt19937 rng(2895);
    for (int it = 0; it < 200 && ok; it++) {
        int n = 1 + rng() % 2; vector<int> p(n), t(4 * n); for (auto &x : p) x = rng() % 10; for (auto &x : t) x = 1 + rng() % 10;
        int exp = brute(p, t); if (Solution().minProcessingTime(p, t) != exp) ok = false;
    }
    cout << (ok ? "OK 2895" : "FAIL 2895") << "\n";
}
