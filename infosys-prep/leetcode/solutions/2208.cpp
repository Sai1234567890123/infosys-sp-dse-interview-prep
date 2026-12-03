// LC 2208 Minimum Operations to Halve Array Sum
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int halveArray(vector<int>& nums) {
        priority_queue<double> pq(nums.begin(), nums.end());   // max-heap
        double total = accumulate(nums.begin(), nums.end(), 0.0);
        double removed = 0;
        int ops = 0;
        while (removed < total / 2) {
            double x = pq.top(); pq.pop();       // halving the largest value removes the most
            removed += x / 2;
            pq.push(x / 2);                      // the half can be chosen again later
            ops++;
        }
        return ops;
    }
};
// ---- tests ----
int bestOps;
void go(vector<double>& v, double target, double removed, int ops) {
    if (removed >= target) { bestOps = min(bestOps, ops); return; }
    if (ops + 1 >= bestOps) return;
    for (auto &x : v) { double old = x; x /= 2; go(v, target, removed + old / 2, ops + 1); x = old; }
}
int main() {
    bool ok = true;
    { vector<int> a{5,19,8,1}; ok &= Solution().halveArray(a) == 3; }
    { vector<int> a{3,8,20}; ok &= Solution().halveArray(a) == 3; }
    if (!ok) cout << "FAIL 2208 example\n";
    mt19937 rng(79);
    for (int it = 0; it < 300 && ok; it++) {
        int n = 1 + rng() % 4; vector<int> a(n); for (auto &x : a) x = 1 + rng() % 30;
        vector<double> v(a.begin(), a.end()); double s = accumulate(v.begin(), v.end(), 0.0);
        bestOps = n + 1;                          // halving every element once always works
        go(v, s / 2, 0, 0);
        if (Solution().halveArray(a) != bestOps) { ok = false; cout << "FAIL 2208 brute\n"; }
    }
    if (ok) cout << "OK 2208\n";
}
