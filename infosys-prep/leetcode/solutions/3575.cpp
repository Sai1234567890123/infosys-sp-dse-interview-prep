// LC 3575 Maximum Good Subtree Score
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int goodSubtreeSum(vector<int>& vals, vector<int>& par) {
        int n = vals.size();
        const int FULL = 1 << 10;
        vector<vector<int>> ch(n);
        for (int i = 1; i < n; i++) ch[par[i]].push_back(i);
        // dp[u][mask] = best sum of a subset in u's subtree using exactly the digits in mask (-1 = impossible)
        vector<vector<long long>> dp(n);
        vector<int> order{0};                                   // BFS order: parents before children
        for (size_t i = 0; i < order.size(); i++) for (int c : ch[order[i]]) order.push_back(c);
        long long total = 0;
        for (int idx = n - 1; idx >= 0; idx--) {
            int u = order[idx];
            vector<long long> cur(FULL, -1); cur[0] = 0;
            int m = 0; bool good = true;                        // digit mask of vals[u]
            for (int x = vals[u]; x; x /= 10) { int d = x % 10; if (m >> d & 1) good = false; m |= 1 << d; }
            if (good) cur[m] = vals[u];                         // a value with a repeated digit can never be chosen
            for (int c : ch[u]) {                               // merge child: split each mask into disjoint parts
                vector<long long> nxt(FULL, -1);
                for (int mask = 0; mask < FULL; mask++)
                    for (int sub = mask; ; sub = (sub - 1) & mask) {
                        if (cur[sub] >= 0 && dp[c][mask ^ sub] >= 0) nxt[mask] = max(nxt[mask], cur[sub] + dp[c][mask ^ sub]);
                        if (sub == 0) break;
                    }
                cur = move(nxt);
                vector<long long>().swap(dp[c]);                // child table no longer needed
            }
            total += *max_element(cur.begin(), cur.end());     // maxScore[u]
            dp[u] = move(cur);
        }
        return (int)(total % 1000000007LL);
    }
};
// ---- tests ----
int brute(vector<int>& vals, vector<int>& par) {
    int n = vals.size(); long long total = 0;
    for (int u = 0; u < n; u++) {
        vector<int> sub; for (int v = 0; v < n; v++) { int x = v; while (x != -1 && x != u) x = par[x]; if (x == u) sub.push_back(v); }
        long long best = 0; int s = sub.size();
        for (int m = 0; m < (1 << s); m++) {
            int cnt[10] = {0}; long long sum = 0; bool ok = true;
            for (int i = 0; i < s; i++) if (m >> i & 1) { sum += vals[sub[i]]; for (int x = vals[sub[i]]; x; x /= 10) if (++cnt[x % 10] > 1) ok = false; }
            if (ok) best = max(best, sum);
        }
        total += best;
    }
    return total % 1000000007LL;
}
int main() {
    bool ok = true;
    { vector<int> v{2,3}, p{-1,0}; ok &= Solution().goodSubtreeSum(v, p) == 8; }
    { vector<int> v{1,5,2}, p{-1,0,0}; ok &= Solution().goodSubtreeSum(v, p) == 15; }
    { vector<int> v{34,1,2}, p{-1,0,1}; ok &= Solution().goodSubtreeSum(v, p) == 42; }
    { vector<int> v{3,22,5}, p{-1,0,1}; ok &= Solution().goodSubtreeSum(v, p) == 18; }
    if (!ok) { cout << "FAIL 3575 examples\n"; return 0; }
    mt19937 rng(97);
    for (int it = 0; it < 300; it++) {
        int n = 1 + rng() % 10; vector<int> p(n); p[0] = -1; for (int i = 1; i < n; i++) p[i] = rng() % i;
        vector<int> v(n); for (auto &x : v) { int len = 1 + rng() % 3; x = 0; for (int d = 0; d < len; d++) x = x * 10 + (d == 0 ? 1 + rng() % 9 : rng() % 10); }
        if (Solution().goodSubtreeSum(v, p) != brute(v, p)) { cout << "FAIL 3575 brute\n"; return 0; }
    }
    { // speed: 500 nodes, star and chain
        vector<int> v(500), p(500); for (int i = 0; i < 500; i++) { v[i] = 1 + rng() % 1000000000; p[i] = i ? (int)(rng() % i) : -1; }
        Solution().goodSubtreeSum(v, p);
    }
    cout << "OK 3575\n";
}
