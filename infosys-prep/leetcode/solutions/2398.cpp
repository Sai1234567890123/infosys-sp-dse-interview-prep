// LC 2398 Maximum Number of Robots Within Budget
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumRobots(vector<int>& chargeTimes, vector<int>& runningCosts, long long budget) {
        int n = chargeTimes.size(), best = 0, l = 0;
        deque<int> dq;                      // indices in window, chargeTimes decreasing -> front is the max
        long long sum = 0;                  // sum of runningCosts in window [l..r]
        for (int r = 0; r < n; r++) {
            while (!dq.empty() && chargeTimes[dq.back()] <= chargeTimes[r]) dq.pop_back();
            dq.push_back(r);
            sum += runningCosts[r];
            // cost only grows when the window grows, so shrink from the left until it fits
            while (l <= r && chargeTimes[dq.front()] + (long long)(r - l + 1) * sum > budget) {
                sum -= runningCosts[l];
                if (dq.front() == l) dq.pop_front();
                l++;
            }
            best = max(best, r - l + 1);
        }
        return best;
    }
};
// ---- tests ----
int brute(const vector<int>& c, const vector<int>& rc, long long b) {
    int n = c.size(), best = 0;
    for (int i = 0; i < n; i++) { long long mx = 0, s = 0; for (int j = i; j < n; j++) { mx = max(mx, (long long)c[j]); s += rc[j]; if (mx + (j - i + 1) * s <= b) best = max(best, j - i + 1); } }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> c{3,6,1,3,4}, r{2,1,3,4,5}; ok &= Solution().maximumRobots(c, r, 25) == 3; }
    { vector<int> c{11,12,19}, r{10,8,7}; ok &= Solution().maximumRobots(c, r, 19) == 0; }
    mt19937 rng(31);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> c(n), r(n); for (int i = 0; i < n; i++) { c[i] = 1 + rng() % 20; r[i] = 1 + rng() % 6; }
        long long b = 1 + rng() % 150;
        if (Solution().maximumRobots(c, r, b) != brute(c, r, b)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2398" : "FAIL 2398") << "\n";
}
