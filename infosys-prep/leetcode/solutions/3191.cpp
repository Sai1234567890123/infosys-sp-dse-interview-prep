// LC 3191 Minimum Operations to Make Binary Array Elements Equal to One I
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size(), ops = 0;
        // the leftmost 0 can only be fixed by flipping the window that starts at it
        // (windows starting earlier would break already-fixed 1s), so the greedy choice is forced
        for (int i = 0; i + 2 < n; i++) {
            if (nums[i] == 0) {
                nums[i] ^= 1; nums[i + 1] ^= 1; nums[i + 2] ^= 1;
                ops++;
            }
        }
        return (nums[n - 2] && nums[n - 1]) ? ops : -1;   // last two cannot start a window of 3
    }
};
// ---- tests ----
int brute(vector<int>& a) {   // BFS over all bitmasks
    int n = a.size(), s = 0; for (int i = 0; i < n; i++) if (a[i]) s |= 1 << i;
    vector<int> d(1 << n, -1); queue<int> q; q.push(s); d[s] = 0;
    while (!q.empty()) { int u = q.front(); q.pop(); if (u == (1 << n) - 1) return d[u];
        for (int i = 0; i + 2 < n; i++) { int v = u ^ (7 << i); if (d[v] == -1) { d[v] = d[u] + 1; q.push(v); } } }
    return -1;
}
int main() {
    bool ok = true;
    auto chk = [&](vector<int> a, int exp) { int r = Solution().minOperations(a); if (r != exp) { ok = false; cout << "got " << r << " exp " << exp << "\n"; } };
    chk({0,1,1,1,0,0}, 3);
    chk({0,1,1,1}, -1);
    mt19937 rng(163);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 3 + rng() % 10; vector<int> a(n); for (auto &x : a) x = rng() % 2;
        chk(a, brute(a));
    }
    cout << (ok ? "OK 3191" : "FAIL 3191") << "\n";
}
