// LC 3192 Minimum Operations to Make Binary Array Elements Equal to One II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int ops = 0;
        for (int x : nums) {
            int cur = x ^ (ops & 1);   // value after all earlier suffix flips
            if (cur == 0) ops++;       // must flip the suffix starting here
        }
        return ops;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](vector<int> v, int exp) { int r = Solution().minOperations(v); if (r != exp) { ok = false; printf("FAIL 3192 got %d exp %d\n", r, exp); } };
    chk({0,1,1,0,1}, 4); chk({1,0,0,0}, 1);
    for (int n = 1; n <= 8; n++) {             // brute: BFS over all bitmask states
        vector<int> d(1 << n, -1); int full = (1 << n) - 1; d[full] = 0; queue<int> q; q.push(full);
        while (!q.empty()) { int s = q.front(); q.pop(); for (int i = 0; i < n; i++) { int t = s ^ (full & ~((1 << i) - 1)); if (d[t] < 0) { d[t] = d[s] + 1; q.push(t); } } }
        for (int s = 0; s <= full; s++) { vector<int> v(n); for (int i = 0; i < n; i++) v[i] = s >> i & 1; chk(v, d[s]); }
    }
    if (ok) puts("OK 3192");
}
