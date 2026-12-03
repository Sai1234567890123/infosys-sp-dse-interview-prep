// LC 3017 Count the Number of Houses at a Certain Distance II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<long long> countOfPairs(int n, int x, int y) {
        if (x > y) swap(x, y);
        vector<long long> res(n, 0);
        if (y - x <= 1) {                              // extra street changes nothing: plain path
            for (int k = 1; k <= n; k++) res[k - 1] = 2LL * (n - k);
            return res;
        }
        // shape: left tail (a nodes) - cycle x..y (L nodes) - right tail (b nodes)
        int L = y - x + 1, a = x - 1, b = n - y;
        vector<long long> cnt(n + 2, 0), diff(n + 3, 0);   // unordered pair counts by distance
        auto addRange = [&](int lo, int hi, long long v) { if (lo <= hi) { diff[lo] += v; diff[hi + 1] -= v; } };
        for (int k = 1; k <= a; k++) cnt[k] += a + 1 - k;  // pairs inside {x} + left tail (a path)
        for (int k = 1; k <= b; k++) cnt[k] += b + 1 - k;  // pairs inside {y} + right tail
        for (int d = 1; 2 * d <= L; d++) {
            cnt[d] += (2 * d == L) ? L / 2 : L;            // pairs inside the cycle at distance d
            int m = (2 * d == L) ? 1 : 2;                  // cycle nodes at distance d from x (or from y)
            addRange(d + 1, d + a, m);                     // left-tail node at depth p (1..a): distance p + d
            addRange(d + 1, d + b, m);                     // right-tail node at depth q (1..b): distance q + d
        }
        for (int p = 1; p <= a; p++) addRange(p + 2, p + b + 1, 1);   // left depth p to right depth q: p + 1 + q
        long long run = 0;
        for (int k = 1; k <= n; k++) {
            run += diff[k];
            res[k - 1] = 2 * (cnt[k] + run);               // ordered pairs = 2 * unordered
        }
        return res;
    }
};
// ---- tests ----
vector<long long> brute(int n, int x, int y) {
    vector<vector<int>> g(n + 1);
    for (int i = 1; i < n; i++) { g[i].push_back(i + 1); g[i + 1].push_back(i); }
    if (x != y) { g[x].push_back(y); g[y].push_back(x); }
    vector<long long> res(n, 0);
    for (int s = 1; s <= n; s++) {
        vector<int> d(n + 1, -1); queue<int> q; q.push(s); d[s] = 0;
        while (!q.empty()) { int u = q.front(); q.pop(); for (int v : g[u]) if (d[v] < 0) { d[v] = d[u] + 1; q.push(v); } }
        for (int t = 1; t <= n; t++) if (t != s) res[d[t] - 1]++;
    }
    return res;
}
int main() {
    bool ok = true;
    auto check = [&](int n, int x, int y, vector<long long> exp, const char* name) {
        if (Solution().countOfPairs(n, x, y) != exp) { ok = false; cout << name << " failed " << n << " " << x << " " << y << "\n"; }
    };
    check(3, 1, 3, {6,0,0}, "ex1");
    check(5, 2, 4, {10,8,2,0,0}, "ex2");
    check(4, 1, 1, {6,4,2,0}, "ex3");
    for (int n = 2; n <= 14 && ok; n++) for (int x = 1; x <= n; x++) for (int y = 1; y <= n; y++) check(n, x, y, brute(n, x, y), "brute");
    cout << (ok ? "OK 3017" : "FAIL 3017") << "\n";
}
