// LC 3281 Maximize Score of Numbers in Ranges
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxPossibleScore(vector<int>& start, int d) {
        sort(start.begin(), start.end());
        int n = start.size();
        // can every consecutive pair be at least gap apart? place each number as low as allowed
        auto can = [&](long long gap) {
            long long prev = start[0];
            for (int i = 1; i < n; i++) {
                long long cur = max((long long)start[i], prev + gap);
                if (cur > (long long)start[i] + d) return false;
                prev = cur;
            }
            return true;
        };
        long long lo = 0, hi = (start[n - 1] + (long long)d - start[0]) / (n - 1);   // upper bound on the answer
        while (lo < hi) {                       // largest gap with can(gap) true
            long long mid = lo + (hi - lo + 1) / 2;
            if (can(mid)) lo = mid; else hi = mid - 1;
        }
        return (int)lo;
    }
};
// ---- tests ----
int brute(const vector<int>& s, int d) {
    int n = s.size(), best = 0; vector<int> pick(n);
    function<void(int)> go = [&](int i) {
        if (i == n) { int mn = INT_MAX; for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) mn = min(mn, abs(pick[a] - pick[b])); best = max(best, mn); return; }
        for (int v = s[i]; v <= s[i] + d; v++) { pick[i] = v; go(i + 1); }
    };
    go(0); return best;
}
int main() {
    bool ok = true;
    { vector<int> s{6,0,3}; ok &= Solution().maxPossibleScore(s, 2) == 4; }
    { vector<int> s{2,6,13,13}; ok &= Solution().maxPossibleScore(s, 5) == 5; }
    { vector<int> s{0,1000000000}; ok &= Solution().maxPossibleScore(s, 1000000000) == 2000000000; }
    mt19937 rng(17);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 3, d = rng() % 5; vector<int> s(n); for (auto& x : s) x = rng() % 10;
        vector<int> c = s;
        if (Solution().maxPossibleScore(c, d) != brute(s, d)) ok = false;
    }
    cout << (ok ? "OK 3281" : "FAIL 3281") << "\n";
}
