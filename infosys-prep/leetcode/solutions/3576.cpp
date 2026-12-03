// LC 3576 Transform Array to All Equal Elements
#include <bits/stdc++.h>
using namespace std;
class Solution {
    // operations needed to make every element equal to target, or INT_MAX if impossible
    int need(vector<int> a, int target) {
        int ops = 0, n = a.size();
        for (int i = 0; i + 1 < n; i++)
            if (a[i] != target) { a[i] = -a[i]; a[i + 1] = -a[i + 1]; ops++; }   // forced flip of (i, i+1)
        return a[n - 1] == target ? ops : INT_MAX;
    }
public:
    bool canMakeEqual(vector<int>& nums, int k) {
        return min(need(nums, 1), need(nums, -1)) <= k;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int k, bool exp) { bool r = Solution().canMakeEqual(v, k); if (r != exp) { ok = false; printf("FAIL 3576 got %d exp %d\n", r, exp); } };
    chk({1,-1,1,-1,1}, 3, true); chk({-1,-1,-1,1,1,1}, 5, false);
    for (int n = 1; n <= 8; n++) {   // brute: BFS over sign patterns
        int full = (1 << n) - 1; vector<int> d(1 << n, -1); queue<int> q;
        d[0] = 0; q.push(0); d[full] = 0; q.push(full);   // multi-source from both goals (op is its own inverse)
        while (!q.empty()) { int u = q.front(); q.pop(); for (int i = 0; i + 1 < n; i++) { int v = u ^ (3 << i); if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } } }
        for (int m = 0; m <= full; m++) for (int k = 1; k <= n; k++) {
            vector<int> v(n); for (int i = 0; i < n; i++) v[i] = (m >> i & 1) ? 1 : -1;
            chk(v, k, d[m] >= 0 && d[m] <= k);
        }
    }
    if (ok) puts("OK 3576");
}
