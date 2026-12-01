// LC 3569 Maximize Count of Distinct Primes After Split
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int m;
    vector<int> mx, lz;                       // segment tree: range add, range max
    void add(int x, int l, int r, int ql, int qr, int v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { mx[x] += v; lz[x] += v; return; }
        int mid = (l + r) / 2;
        add(2 * x, l, mid, ql, qr, v); add(2 * x + 1, mid + 1, r, ql, qr, v);
        mx[x] = max(mx[2 * x], mx[2 * x + 1]) + lz[x];
    }
    int query(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return INT_MIN / 2;
        if (ql <= l && r <= qr) return mx[x];
        int mid = (l + r) / 2;
        return max(query(2 * x, l, mid, ql, qr), query(2 * x + 1, mid + 1, r, ql, qr)) + lz[x];
    }
    // a prime with first index f and last index l is counted twice for split points k in [f+1, l]
    void apply(const set<int>& s, int v) {
        if (s.size() >= 2) add(1, 0, m - 1, *s.begin() + 1, *s.rbegin(), v);
    }
public:
    vector<int> maximumCount(vector<int>& nums, vector<vector<int>>& queries) {
        const int MX = 100000;
        vector<bool> comp(MX + 1, false); comp[0] = comp[1] = true;
        for (int i = 2; (long long)i * i <= MX; i++) if (!comp[i]) for (int j = i * i; j <= MX; j += i) comp[j] = true;
        int n = nums.size(); m = n;
        mx.assign(4 * n, 0); lz.assign(4 * n, 0);
        map<int, set<int>> pos;               // prime -> indices where it occurs
        for (int i = 0; i < n; i++) if (!comp[nums[i]]) pos[nums[i]].insert(i);
        for (auto& [p, s] : pos) apply(s, 1);
        vector<int> res;
        for (auto& q : queries) {
            int i = q[0], v = q[1];
            if (!comp[nums[i]]) {             // remove old value
                auto& s = pos[nums[i]];
                apply(s, -1); s.erase(i); apply(s, 1);
                if (s.empty()) pos.erase(nums[i]);
            }
            nums[i] = v;
            if (!comp[v]) {                   // insert new value
                auto& s = pos[v];
                apply(s, -1); s.insert(i); apply(s, 1);
            }
            // best split k in [1, n-1]: distinct primes + primes on both sides
            res.push_back((int)pos.size() + query(1, 0, n - 1, 1, n - 1));
        }
        return res;
    }
};
// ---- tests ----
bool isP(int x) { if (x < 2) return false; for (int d = 2; d * d <= x; d++) if (x % d == 0) return false; return true; }
vector<int> brute(vector<int> a, vector<vector<int>> qs) {
    vector<int> r; int n = a.size();
    for (auto& q : qs) {
        a[q[0]] = q[1]; int best = 0;
        for (int k = 1; k < n; k++) {
            set<int> L, R;
            for (int i = 0; i < k; i++) if (isP(a[i])) L.insert(a[i]);
            for (int i = k; i < n; i++) if (isP(a[i])) R.insert(a[i]);
            best = max(best, (int)(L.size() + R.size()));
        }
        r.push_back(best);
    }
    return r;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> a = {2,1,3,1,2}; vector<vector<int>> q = {{1,2},{3,3}}; ok &= s.maximumCount(a, q) == vector<int>({3,4}); }
    { Solution s; vector<int> a = {2,1,4}; vector<vector<int>> q = {{0,1}}; ok &= s.maximumCount(a, q) == vector<int>({0}); }
    mt19937 rng(1);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 8 + 2; vector<int> a(n); for (auto& x : a) x = rng() % 12 + 1;
        int Q = rng() % 6 + 1; vector<vector<int>> qs; for (int i = 0; i < Q; i++) qs.push_back({(int)(rng() % n), (int)(rng() % 12 + 1)});
        Solution s; vector<int> b = a;
        if (s.maximumCount(b, qs) != brute(a, qs)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3569" : "FAIL 3569") << endl;
}
