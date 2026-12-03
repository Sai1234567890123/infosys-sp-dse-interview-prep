// LC 3161 Block Placement Queries
#include <bits/stdc++.h>
using namespace std;
class Solution {
    int N;
    vector<int> tr;                                // segment tree: max gap stored at obstacle positions
    void update(int node, int l, int r, int pos, int val) {
        if (l == r) { tr[node] = val; return; }
        int m = (l + r) / 2;
        if (pos <= m) update(2 * node, l, m, pos, val); else update(2 * node + 1, m + 1, r, pos, val);
        tr[node] = max(tr[2 * node], tr[2 * node + 1]);
    }
    int query(int node, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return tr[node];
        int m = (l + r) / 2;
        return max(query(2 * node, l, m, ql, qr), query(2 * node + 1, m + 1, r, ql, qr));
    }
public:
    vector<bool> getResults(vector<vector<int>>& queries) {
        N = 0;
        for (auto &q : queries) N = max(N, q[1]);
        tr.assign(4 * (N + 1), 0);
        set<int> obs{0};                           // treat 0 as an obstacle: the line starts there
        vector<bool> res;
        for (auto &q : queries) {
            int x = q[1];
            if (q[0] == 1) {
                auto it = obs.insert(x).first;
                int before = *prev(it);              // nearest obstacle on the left
                update(1, 0, N, x, x - before);    // gap that ends at x
                auto nx = next(it);
                if (nx != obs.end()) update(1, 0, N, *nx, *nx - x);   // the next gap got shorter
            } else {
                int sz = q[2];
                int last = *prev(obs.upper_bound(x));   // last obstacle at or before x
                int best = max(query(1, 0, N, 0, last), x - last);   // full gaps up to 'last', then the tail
                res.push_back(best >= sz);
            }
        }
        return res;
    }
};
// ---- tests ----
vector<bool> brute(const vector<vector<int>>& qs) {
    set<int> s{0}; vector<bool> r;
    for (auto &q : qs) {
        if (q[0] == 1) { s.insert(q[1]); continue; }
        int best = 0, prev = 0;
        for (int p : s) { if (p > q[1]) break; best = max(best, p - prev); prev = p; }
        best = max(best, q[1] - prev);
        r.push_back(best >= q[2]);
    }
    return r;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{1,2},{2,3,3},{2,3,1},{2,2,2}}; if (Solution().getResults(q) != vector<bool>{false,true,true}) ok = false; }
    { vector<vector<int>> q{{1,7},{2,7,6},{1,2},{2,7,5},{2,7,6}}; if (Solution().getResults(q) != vector<bool>{true,true,false}) ok = false; }
    mt19937 rng(137);
    for (int it = 0; it < 400 && ok; it++) {
        int Q = 1 + rng() % 20; vector<vector<int>> q; set<int> used;
        for (int i = 0; i < Q; i++) {
            int x = 1 + rng() % 25;
            if (rng() % 2 && !used.count(x)) { used.insert(x); q.push_back({1, x}); }
            else q.push_back({2, x, 1 + (int)(rng() % 25)});
        }
        q.push_back({2, 1 + (int)(rng() % 25), 1 + (int)(rng() % 10)});
        if (brute(q) != Solution().getResults(q)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 3161" : "FAIL 3161") << "\n";
}
