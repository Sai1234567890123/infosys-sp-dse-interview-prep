// LC 1889 Minimum Space Wasted From Packaging
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minWastedSpace(vector<int>& packages, vector<vector<int>>& boxes) {
        sort(packages.begin(), packages.end());
        int n = packages.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + packages[i];
        long long best = LLONG_MAX;
        for (auto& b : boxes) {
            sort(b.begin(), b.end());
            if (b.back() < packages.back()) continue;   // the largest package does not fit
            long long total = 0; int done = 0;           // packages [0, done) already boxed
            for (int sz : b) {
                // every not-yet-boxed package with size <= sz goes into a box of size sz
                int upto = upper_bound(packages.begin(), packages.end(), sz) - packages.begin();
                total += (long long)(upto - done) * sz - (pre[upto] - pre[done]);
                done = upto;
                if (done == n) break;
            }
            best = min(best, total);   // compare real values; take the modulus only at the end
        }
        return best == LLONG_MAX ? -1 : (int)(best % 1000000007);
    }
};
// ---- tests ----
long long brute(vector<int> p, vector<vector<int>> bx) {
    long long best = LLONG_MAX;
    for (auto& b : bx) {
        long long t = 0; bool g = true;
        for (int x : p) { int s = INT_MAX; for (int y : b) if (y >= x) s = min(s, y); if (s == INT_MAX) { g = false; break; } t += s - x; }
        if (g) best = min(best, t);
    }
    return best == LLONG_MAX ? -1 : best % 1000000007;
}
int main() {
    bool ok = true;
    { vector<int> p{2,3,5}; vector<vector<int>> b{{4,8},{2,8}}; ok &= Solution().minWastedSpace(p, b) == 6; }
    { vector<int> p{2,3,5}; vector<vector<int>> b{{1,4},{2,3},{3,4}}; ok &= Solution().minWastedSpace(p, b) == -1; }
    { vector<int> p{3,5,8,10,11,12}; vector<vector<int>> b{{12},{11,9},{10,5,14}}; ok &= Solution().minWastedSpace(p, b) == 9; }
    if (!ok) { cout << "FAIL 1889 examples\n"; return 0; }
    mt19937 rng(157);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 8, m = 1 + rng() % 4; vector<int> p(n); for (auto& x : p) x = 1 + rng() % 20;
        vector<vector<int>> b(m); for (auto& v : b) { set<int> s; int k = 1 + rng() % 4; while ((int)s.size() < k) s.insert(1 + rng() % 22); v.assign(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng); }
        auto p2 = p; auto b2 = b;
        if (Solution().minWastedSpace(p2, b2) != brute(p, b)) { ok = false; break; }
    }
    cout << (ok ? "OK 1889" : "FAIL 1889 brute") << "\n";
}
