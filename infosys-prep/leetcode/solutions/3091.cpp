// LC 3091 Apply Operations to Make Sum of Array Greater Than or Equal to k
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minOperations(int k) {
        int best = INT_MAX;
        for (int v = 1; v <= k; v++) {
            // raise the single 1 to v (v-1 ops), then duplicate until count*v >= k
            int copies = (k + v - 1) / v;
            best = min(best, (v - 1) + (copies - 1));
        }
        return best;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    auto chk = [&](int k, int exp) { int r = Solution().minOperations(k); if (r != exp) { ok = false; printf("FAIL 3091 %d got %d exp %d\n", k, r, exp); } };
    chk(11, 5); chk(1, 0);
    for (int k = 1; k <= 14; k++) {   // brute: BFS over multisets (increase any / duplicate any)
        map<vector<int>, int> d; vector<int> s0 = {1}; d[s0] = 0; queue<vector<int>> q; q.push(s0); int ans = -1;
        while (!q.empty()) { auto u = q.front(); q.pop(); int sum = accumulate(u.begin(), u.end(), 0);
            if (sum >= k) { ans = d[u]; break; }
            for (size_t i = 0; i < u.size(); i++) { for (int op = 0; op < 2; op++) { auto v = u; if (op == 0) v[i]++; else v.push_back(u[i]); sort(v.begin(), v.end()); if (!d.count(v)) { d[v] = d[u] + 1; q.push(v); } } } }
        chk(k, ans);
    }
    if (ok) puts("OK 3091");
}
