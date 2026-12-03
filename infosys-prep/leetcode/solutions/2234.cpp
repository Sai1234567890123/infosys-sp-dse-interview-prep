// LC 2234 Maximum Total Beauty of the Gardens
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    long long maximumBeauty(vector<int>& flowers, long long newFlowers, int target, int full, int partial) {
        int n = flowers.size();
        vector<long long> f(n);
        for (int i = 0; i < n; i++) f[i] = min(flowers[i], target);   // more than target is useless
        sort(f.begin(), f.end());
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + f[i];
        int lim = lower_bound(f.begin(), f.end(), (long long)target) - f.begin();  // gardens below target
        long long best = 0;
        // i = number of incomplete gardens: the i smallest stay incomplete, the rest are filled to target
        for (int i = 0; i <= lim; i++) {
            long long cost = (long long)target * (n - i) - (pre[n] - pre[i]);
            if (cost > newFlowers) continue;
            long long r = newFlowers - cost, beauty = (long long)(n - i) * full;
            if (i > 0) {
                // largest p such that raising the p smallest up to f[p-1] fits in r
                int lo = 1, hi = i;
                while (lo < hi) {
                    int mid = (lo + hi + 1) / 2;
                    if (f[mid - 1] * mid - pre[mid] <= r) lo = mid; else hi = mid - 1;
                }
                long long m = min((long long)target - 1, (r + pre[lo]) / lo);  // level them evenly, stay incomplete
                beauty += m * partial;
            }
            best = max(best, beauty);
        }
        return best;
    }
};
// ---- tests ----
long long bruteBest; 
void rec(vector<long long>& g, int i, long long left, int target, int full, int partial) {
    if (i == (int)g.size()) {
        long long comp = 0, mn = LLONG_MAX; for (auto x : g) { if (x >= target) comp++; else mn = min(mn, x); }
        bruteBest = max(bruteBest, comp * full + (mn == LLONG_MAX ? 0 : mn * partial)); return;
    }
    for (long long add = 0; add <= left; add++) { g[i] += add; rec(g, i + 1, left - add, target, full, partial); g[i] -= add; }
}
int main() {
    bool ok = true;
    { vector<int> f{1,3,1,1}; ok &= Solution().maximumBeauty(f, 7, 6, 12, 1) == 14; }
    { vector<int> f{2,4,5,3}; ok &= Solution().maximumBeauty(f, 10, 5, 2, 6) == 30; }
    if (!ok) { cout << "FAIL 2234 examples\n"; return 0; }
    mt19937 rng(103);
    for (int it = 0; it < 500; it++) {
        int n = 1 + rng() % 4; vector<int> f(n); for (auto& x : f) x = 1 + rng() % 7;
        long long nf = 1 + rng() % 8; int target = 1 + rng() % 7, full = 1 + rng() % 10, partial = 1 + rng() % 10;
        vector<long long> g(f.begin(), f.end()); bruteBest = 0; rec(g, 0, nf, target, full, partial);
        if (Solution().maximumBeauty(f, nf, target, full, partial) != bruteBest) { cout << "FAIL 2234 brute\n"; return 0; }
    }
    cout << "OK 2234\n";
}
