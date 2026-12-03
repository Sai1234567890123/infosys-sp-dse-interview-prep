// LC 1703 Minimum Adjacent Swaps for K Consecutive Ones
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minMoves(vector<int>& nums, int k) {
        // q[t] = (position of t-th one) - t. Packing ones p[i..i+k-1] into a block = making their q values
        // equal, and the cost is sum |q - target|, minimised by the median of the window.
        vector<long long> q;
        for (int i = 0; i < (int)nums.size(); i++) if (nums[i]) q.push_back(i - (long long)q.size());
        int m = q.size();
        vector<long long> pre(m + 1, 0);
        for (int i = 0; i < m; i++) pre[i + 1] = pre[i] + q[i];
        long long best = LLONG_MAX;
        for (int i = 0; i + k <= m; i++) {               // window q[i .. i+k-1]
            int mid = i + k / 2;
            long long med = q[mid];
            long long left = med * (mid - i) - (pre[mid] - pre[i]);                 // raise left part to med
            long long right = (pre[i + k] - pre[mid + 1]) - med * (i + k - 1 - mid); // lower right part to med
            best = min(best, left + right);
        }
        return (int)best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k) {   // BFS over all arrays reachable by adjacent swaps
    int n = a.size(), start = 0; for (int i = 0; i < n; i++) if (a[i]) start |= 1 << i;
    auto good = [&](int s) { int run = 0; for (int i = 0; i < n; i++) { run = (s >> i & 1) ? run + 1 : 0; if (run >= k) return true; } return false; };
    vector<int> d(1 << n, -1); queue<int> q; q.push(start); d[start] = 0;
    while (!q.empty()) {
        int s = q.front(); q.pop(); if (good(s)) return d[s];
        for (int i = 0; i + 1 < n; i++) { int b1 = s >> i & 1, b2 = s >> (i + 1) & 1; if (b1 == b2) continue;
            int t = s ^ (1 << i) ^ (1 << (i + 1)); if (d[t] == -1) { d[t] = d[s] + 1; q.push(t); } }
    }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int k, int exp) { int r = Solution().minMoves(a, k); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({1,0,0,1,0,1}, 2, 1);
    chk({1,0,0,0,0,0,1,1}, 3, 5);
    chk({1,1,0,1}, 2, 0);
    mt19937 rng(127);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 10; vector<int> a(n); int ones = 0;
        for (auto &x : a) { x = rng() % 2; ones += x; }
        if (ones == 0) { a[rng() % n] = 1; ones = 1; }
        int k = 1 + rng() % ones; chk(a, k, brute(a, k));
    }
    cout << (ok ? "OK 1703" : "FAIL 1703") << "\n";
}
