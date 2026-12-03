// LC 3542 Minimum Operations to Convert All Elements to Zero
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        vector<int> st;                                // strictly increasing stack of positive values
        int ops = 0;
        for (int x : nums) {
            // a smaller value between two equal values splits them into separate operations
            while (!st.empty() && st.back() > x) st.pop_back();
            if (x == 0) continue;                      // zeros cut the array and never need work
            if (st.empty() || st.back() < x) {         // new value not covered by an earlier equal one
                st.push_back(x);
                ops++;
            }                                          // st.back() == x: same operation as before
        }
        return ops;
    }
};
// ---- tests ----
int brute(const vector<int>& a) {                      // BFS over which positions are already zero
    int n = a.size(), start = 0, full = (1 << n) - 1;
    for (int i = 0; i < n; i++) if (a[i] == 0) start |= 1 << i;
    vector<int> d(1 << n, -1); queue<int> q; q.push(start); d[start] = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == full) return d[u];
        for (int i = 0; i < n; i++) for (int j = i; j < n; j++) {
            int mn = INT_MAX;
            for (int k = i; k <= j; k++) mn = min(mn, (u >> k & 1) ? 0 : a[k]);
            if (mn == 0) continue;                     // min is 0 -> nothing changes
            int v = u; for (int k = i; k <= j; k++) if (!(u >> k & 1) && a[k] == mn) v |= 1 << k;
            if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); }
        }
    }
    return -1;
}
int main() {
    bool ok = true;
    { vector<int> a{0,2}; ok &= Solution().minOperations(a) == 1; }
    { vector<int> a{3,1,2,1}; ok &= Solution().minOperations(a) == 3; }
    { vector<int> a{1,2,1,2,1,2}; ok &= Solution().minOperations(a) == 4; }
    mt19937 rng(137);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> a(n); for (auto& x : a) x = rng() % 4;
        if (Solution().minOperations(a) != brute(a)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3542" : "FAIL 3542") << "\n";
}
