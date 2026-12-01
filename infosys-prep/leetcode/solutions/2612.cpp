// LC 2612 Minimum Reverse Operations
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> minReverseOperations(int n, int p, vector<int>& banned, int k) {
        vector<int> ans(n, -1);
        vector<bool> isBanned(n, false);
        for (int b : banned) isBanned[b] = true;
        // unvisited, allowed positions split by parity: from i the reachable targets
        // form a range with step 2, so all have the same parity
        set<int> free[2];
        for (int i = 0; i < n; i++) if (i != p && !isBanned[i]) free[i % 2].insert(i);
        queue<int> q; q.push(p); ans[p] = 0;
        while (!q.empty()) {
            int i = q.front(); q.pop();
            // window [L, L+k-1] must contain i and fit in [0, n-1]; the 1 moves to 2L + k - 1 - i
            int L1 = max(0, i - k + 1), L2 = min(i, n - k);
            int lo = 2 * L1 + k - 1 - i, hi = 2 * L2 + k - 1 - i;
            auto& s = free[lo & 1];
            for (auto it = s.lower_bound(lo); it != s.end() && *it <= hi; it = s.erase(it)) {
                ans[*it] = ans[i] + 1;           // each position is removed once -> O(n log n) total
                q.push(*it);
            }
        }
        return ans;
    }
};
// ---- tests ----
vector<int> brute(int n, int p, vector<int>& banned, int k) {
    vector<int> d(n, -1); set<int> bn(banned.begin(), banned.end()); queue<int> q; q.push(p); d[p] = 0;
    while (!q.empty()) { int i = q.front(); q.pop();
        for (int L = 0; L + k <= n; L++) if (L <= i && i <= L + k - 1) { int j = L + L + k - 1 - i;
            if (!bn.count(j) && d[j] < 0) { d[j] = d[i] + 1; q.push(j); } } }
    return d;
}
int main() {
    bool ok = true;
    vector<int> b1 = {1,2}, b2 = {2,4}, b3 = {0,1,3};
    if (Solution().minReverseOperations(4, 0, b1, 4) != vector<int>{0,-1,-1,1}) { ok = false; cout << "FAIL 2612 ex1\n"; }
    if (Solution().minReverseOperations(5, 0, b2, 3) != vector<int>{0,-1,-1,-1,-1}) { ok = false; cout << "FAIL 2612 ex2\n"; }
    if (Solution().minReverseOperations(4, 2, b3, 1) != vector<int>{-1,-1,0,-1}) { ok = false; cout << "FAIL 2612 ex3\n"; }
    mt19937 rng(33);
    for (int t = 0; t < 500 && ok; t++) {
        int n = rng() % 12 + 1, p = rng() % n, k = rng() % n + 1; vector<int> bn;
        for (int i = 0; i < n; i++) if (i != p && rng() % 4 == 0) bn.push_back(i);
        if (Solution().minReverseOperations(n, p, bn, k) != brute(n, p, bn, k)) { ok = false; cout << "FAIL 2612 brute\n"; }
    }
    if (ok) cout << "OK 2612\n";
}
