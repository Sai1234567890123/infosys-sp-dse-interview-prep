// LC 1923 Longest Common Subpath
#include <bits/stdc++.h>
using namespace std;
class Solution {
    typedef unsigned long long u64;
    static const u64 MOD = (1ULL << 61) - 1;              // large prime modulus: collisions are very unlikely
    static u64 mulmod(u64 a, u64 b) {
        __uint128_t p = (__uint128_t)a * b;
        u64 r = (u64)(p & MOD) + (u64)(p >> 61);
        return r >= MOD ? r - MOD : r;
    }
    u64 base;
    // sorted distinct hashes of all length-L windows of path p
    vector<u64> windows(const vector<int>& p, int L, u64 powL) {
        vector<u64> out; u64 h = 0;
        for (int i = 0; i < (int)p.size(); i++) {
            h = (mulmod(h, base) + (u64)p[i] + 1) % MOD;                        // add p[i] on the right
            if (i >= L) h = (h + MOD - mulmod((u64)p[i-L] + 1, powL)) % MOD;    // drop p[i-L] on the left
            if (i >= L - 1) out.push_back(h);
        }
        sort(out.begin(), out.end()); out.erase(unique(out.begin(), out.end()), out.end());
        return out;
    }
    bool common(vector<vector<int>>& paths, int L) {
        u64 powL = 1; for (int i = 0; i < L; i++) powL = mulmod(powL, base);
        vector<u64> cur = windows(paths[0], L, powL);
        for (size_t k = 1; k < paths.size() && !cur.empty(); k++) {
            vector<u64> nxt = windows(paths[k], L, powL), both;
            set_intersection(cur.begin(), cur.end(), nxt.begin(), nxt.end(), back_inserter(both));
            cur.swap(both);                                                     // hashes shared by all paths so far
        }
        return !cur.empty();
    }
public:
    int longestCommonSubpath(int n, vector<vector<int>>& paths) {
        base = 1000003 + (u64)(chrono::steady_clock::now().time_since_epoch().count() % 1000000);  // random base
        int lo = 0, hi = INT_MAX;
        for (auto &p : paths) hi = min(hi, (int)p.size());
        // if length L is common, every shorter length is common too -> binary search the largest L
        while (lo < hi) {
            int mid = (lo + hi + 1) / 2;
            if (common(paths, mid)) lo = mid; else hi = mid - 1;
        }
        return lo;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& paths) {
    int best = 0;
    for (int L = 1; L <= (int)paths[0].size(); L++) {
        set<vector<int>> cur;
        for (size_t s = 0; s + L <= paths[0].size(); s++) cur.insert(vector<int>(paths[0].begin() + s, paths[0].begin() + s + L));
        for (size_t k = 1; k < paths.size(); k++) {
            set<vector<int>> nx;
            for (size_t s = 0; s + L <= paths[k].size(); s++) { vector<int> v(paths[k].begin() + s, paths[k].begin() + s + L); if (cur.count(v)) nx.insert(v); }
            cur = nx;
        }
        if (!cur.empty()) best = L;
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<vector<int>> p{{0,1,2,3,4},{2,3,4},{4,0,1,2,3}}; ok &= Solution().longestCommonSubpath(5, p) == 2; }
    { vector<vector<int>> p{{0},{1},{2}}; ok &= Solution().longestCommonSubpath(3, p) == 0; }
    { vector<vector<int>> p{{0,1,2,3,4},{4,3,2,1,0}}; ok &= Solution().longestCommonSubpath(5, p) == 1; }
    mt19937 rng(37);
    for (int it = 0; it < 500 && ok; it++) {
        int n = 2 + rng() % 3, m = 2 + rng() % 3; vector<vector<int>> p(m);
        for (auto &q : p) { int len = 1 + rng() % 10; for (int i = 0; i < len; i++) { int c; do c = rng() % n; while (!q.empty() && c == q.back()); q.push_back(c); } }
        if (Solution().longestCommonSubpath(n, p) != brute(p)) ok = false;
    }
    cout << (ok ? "OK 1923" : "FAIL 1923") << "\n";
}
