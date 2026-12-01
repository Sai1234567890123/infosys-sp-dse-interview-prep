// LC 746 Min Cost Climbing Stairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minCostClimbingStairs(vector<int>& cost) {
        // a = min cost to stand on step i-2, b = on step i-1 (steps 0 and 1 are free starts)
        int a = 0, b = 0;
        for (int i = 2; i <= (int)cost.size(); i++) {
            int c = min(b + cost[i - 1], a + cost[i - 2]);   // arrive from one or two steps below
            a = b;
            b = c;
        }
        return b;   // cost to stand on the top (index n)
    }
};
// ---- tests ----
int brute(const vector<int>& c, int i) { int n = c.size(); if (i >= n) return 0; return c[i] + min(brute(c, i + 1), brute(c, i + 2)); }
int main() {
    bool ok = true;
    { vector<int> a{10,15,20}; ok &= Solution().minCostClimbingStairs(a) == 15; }
    { vector<int> a{1,100,1,1,1,100,1,1,100,1}; ok &= Solution().minCostClimbingStairs(a) == 6; }
    mt19937 rng(746);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 2 + rng() % 12; vector<int> a(n); for (auto &x : a) x = rng() % 20;
        int exp = min(brute(a, 0), brute(a, 1)); if (Solution().minCostClimbingStairs(a) != exp) ok = false;
    }
    cout << (ok ? "OK 746" : "FAIL 746") << "\n";
}
