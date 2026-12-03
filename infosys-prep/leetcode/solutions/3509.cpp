// LC 3509 Maximum Product of Subsequences With an Alternating Sum Equal to K
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxProduct(vector<int>& nums, int k, int limit) {
        const int OFF = 1800, W = 2 * OFF + 1;       // |alternating sum| <= 150 * 12 = 1800
        if (abs(k) > OFF) return -1;
        // Reachable products <= limit only use factors 0..12, so there are few of them.
        // Index them; anything above limit collapses into one OVER state (it can still drop to 0 later).
        vector<int> vals = {0, 1};
        set<int> seen = {0, 1};
        for (size_t i = 1; i < vals.size(); i++)
            for (int x = 2; x <= 12; x++) {
                long long m = 1LL * vals[i] * x;
                if (m <= limit && !seen.count(m)) { seen.insert(m); vals.push_back(m); }
            }
        int M = vals.size(), OVER = M;               // index M = "product > limit"
        unordered_map<int, int> idx;
        for (int i = 0; i < M; i++) idx[vals[i]] = i;
        auto mulIdx = [&](int pi, int x) {           // index of (product at pi) * x
            if (x == 0) return idx[0];
            if (pi == OVER) return OVER;
            long long m = 1LL * vals[pi] * x;
            return m > limit ? OVER : idx[(int)m];
        };
        // can[p][j] = bitset of reachable alternating sums (shifted by OFF) for non-empty subsequences
        // whose length parity is p (p = 1 means the next element gets a minus sign) and product index j
        vector<vector<bitset<W>>> can(2, vector<bitset<W>>(M + 1));
        for (int x : nums) {
            auto nxt = can;                          // skipping x keeps every old state
            nxt[1][mulIdx(idx[1], x)][OFF + x] = 1;  // start a new subsequence with x (gets +)
            for (int p = 0; p < 2; p++)
                for (int j = 0; j <= M; j++) {
                    if (can[p][j].none()) continue;
                    int nj = mulIdx(j, x);
                    // p = 0: x is at an even index -> +x (shift up); p = 1: odd index -> -x (shift down)
                    nxt[p ^ 1][nj] |= (p == 0 ? can[p][j] << x : can[p][j] >> x);
                }
            can.swap(nxt);
        }
        int best = -1;
        for (int p = 0; p < 2; p++)
            for (int j = 0; j < M; j++)              // OVER is not allowed as an answer
                if (can[p][j][OFF + k]) best = max(best, vals[j]);
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& a, int k, int limit) {
    int n = a.size(), best = -1;
    for (int m = 1; m < (1 << n); m++) {
        long long s = 0, prod = 1; int c = 0;
        for (int i = 0; i < n; i++) if (m >> i & 1) { s += (c % 2 == 0 ? a[i] : -a[i]); prod *= a[i]; c++; }
        if (s == k && prod <= limit) best = max<long long>(best, prod);
    }
    return best;
}
int main() {
    bool ok = true;
    vector<vector<int>> in = {{1,2,3},{0,2,3},{2,2,3,3}}; vector<int> ks = {2,-5,0}, ls = {10,12,9}, out = {6,-1,9};
    for (int i = 0; i < 3; i++) if (Solution().maxProduct(in[i], ks[i], ls[i]) != out[i]) { ok = false; cout << "FAIL 3509 ex" << i + 1 << "\n"; }
    mt19937 rng(8);
    for (int t = 0; t < 400 && ok; t++) {
        int n = rng() % 12 + 1; vector<int> a(n); for (auto& x : a) x = rng() % 13;
        int k = (int)(rng() % 31) - 15, lim = rng() % 300 + 1;
        if (Solution().maxProduct(a, k, lim) != brute(a, k, lim)) { ok = false; cout << "FAIL 3509 brute\n"; }
    }
    {   // timing: worst case size
        vector<int> a(150); for (auto& x : a) x = rng() % 13;
        auto t0 = chrono::steady_clock::now();
        Solution().maxProduct(a, 7, 5000);
        double ms = chrono::duration<double, milli>(chrono::steady_clock::now() - t0).count();
        if (ms > 2000) { ok = false; cout << "FAIL 3509 slow " << ms << "ms\n"; } else cerr << "3509 big " << ms << "ms\n";
    }
    if (ok) cout << "OK 3509\n";
}
