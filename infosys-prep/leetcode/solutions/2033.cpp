// LC 2033 Minimum Operations to Make a Uni-Value Grid
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<vector<int>>& grid, int x) {
        vector<int> a;
        for (auto &row : grid) for (int v : row) a.push_back(v);
        int r = a[0] % x;
        for (int v : a) if (v % x != r) return -1;   // values can only move in steps of x, so remainders must match
        int mid = a.size() / 2;
        nth_element(a.begin(), a.begin() + mid, a.end());
        int med = a[mid];                            // median minimises sum of |v - target|
        long long ops = 0;
        for (int v : a) ops += abs(v - med) / x;
        return (int)ops;
    }
};
// ---- tests ----
int brute(vector<vector<int>> g, int x) {
    vector<int> a; for (auto &r : g) for (int v : r) a.push_back(v);
    long long best = LLONG_MAX;
    for (int t = 0; t <= 60; t++) {
        long long s = 0; bool okk = true;
        for (int v : a) { if (abs(v - t) % x) { okk = false; break; } s += abs(v - t) / x; }
        if (okk) best = min(best, s);
    }
    return best == LLONG_MAX ? -1 : (int)best;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<vector<int>> g, int x, int exp) { int r = Solution().minOperations(g, x); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({{2,4},{6,8}}, 2, 4);
    chk({{1,5},{2,3}}, 1, 5);
    chk({{1,2},{3,4}}, 2, -1);
    mt19937 rng(5);
    for (int it = 0; it < 400 && ok; it++) {
        int m = 1 + rng() % 3, n = 1 + rng() % 4, x = 1 + rng() % 4;
        vector<vector<int>> g(m, vector<int>(n));
        int base = 1 + rng() % 5;
        for (auto &r : g) for (auto &v : r) v = (rng() % 5 == 0) ? 1 + rng() % 30 : base + x * (rng() % 6);
        chk(g, x, brute(g, x));
    }
    cout << (ok ? "OK 2033" : "FAIL 2033") << "\n";
}
