// LC 3495 Minimum Operations to Make Array Elements Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // total steps of 1..x, where steps(v) = number of base-4 digits of v (divisions by 4 to reach 0)
    long long prefSteps(long long x) {
        long long total = 0, lo = 1;
        for (int d = 1; lo <= x; d++, lo *= 4) {
            long long hi = min(x, lo * 4 - 1);       // numbers in [4^(d-1), 4^d - 1] need d steps
            total += (hi - lo + 1) * d;
        }
        return total;
    }
public:
    long long minOperations(vector<vector<int>>& queries) {
        long long ans = 0;
        for (auto& q : queries) {
            long long s = prefSteps(q[1]) - prefSteps(q[0] - 1);
            ans += (s + 1) / 2;                      // each operation does two single-steps
        }
        return ans;
    }
};
// ---- tests ----
map<vector<int>, int> memo;
int bruteOps(vector<int> v) {   // exact search: v = remaining steps per element; an op lowers two entries (or one, using a zero)
    sort(v.begin(), v.end()); while (!v.empty() && v[0] == 0) v.erase(v.begin());
    if (v.empty()) return 0;
    if (memo.count(v)) return memo[v];
    int best = INT_MAX;
    for (size_t i = 0; i < v.size(); i++) {
        { vector<int> w = v; w[i]--; best = min(best, 1 + bruteOps(w)); }
        for (size_t j = i + 1; j < v.size(); j++) { vector<int> w = v; w[i]--; w[j]--; best = min(best, 1 + bruteOps(w)); }
    }
    return memo[v] = best;
}
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{1,2},{2,4}}, b = {{2,6}};
    ok &= sol.minOperations(a) == 3;
    ok &= sol.minOperations(b) == 4;
    auto st = [](int x) { int c = 0; while (x) { x /= 4; c++; } return c; };
    for (int l = 1; l <= 70 && ok; l++) for (int r = l + 1; r <= l + 5 && r <= 75; r++) {
        vector<int> v; for (int x = l; x <= r; x++) v.push_back(st(x));
        vector<vector<int>> q = {{l, r}};
        if (sol.minOperations(q) != bruteOps(v)) { ok = false; cout << l << " " << r << "\n"; }
    }
    puts(ok ? "OK 3495" : "FAIL 3495");
}
