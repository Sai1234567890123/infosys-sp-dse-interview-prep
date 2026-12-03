// LC 3479 Fruits Into Baskets III
#include <bits/stdc++.h>
using namespace std;
class Solution {
    vector<int> tr;                                   // segment tree: max capacity in a range
    int sz;
    void build(int node, int l, int r, vector<int>& b) {
        if (l == r) { tr[node] = b[l]; return; }
        int mid = (l + r) / 2;
        build(2 * node, l, mid, b); build(2 * node + 1, mid + 1, r, b);
        tr[node] = max(tr[2 * node], tr[2 * node + 1]);
    }
    // find the leftmost basket with capacity >= x, mark it used (0); return false if none
    bool take(int node, int l, int r, int x) {
        if (tr[node] < x) return false;               // nothing big enough in this range
        if (l == r) { tr[node] = 0; return true; }
        int mid = (l + r) / 2;
        bool done = take(2 * node, l, mid, x) || take(2 * node + 1, mid + 1, r, x);   // left first
        tr[node] = max(tr[2 * node], tr[2 * node + 1]);
        return done;
    }
public:
    int numOfUnplacedFruits(vector<int>& fruits, vector<int>& baskets) {
        sz = baskets.size();
        tr.assign(4 * sz, 0);
        build(1, 0, sz - 1, baskets);
        int unplaced = 0;
        for (int f : fruits)
            if (!take(1, 0, sz - 1, f)) unplaced++;
        return unplaced;
    }
};
// ---- tests ----
int brute(vector<int> f, vector<int> b) {
    int un = 0; vector<bool> used(b.size());
    for (int x : f) { bool p = false; for (size_t j = 0; j < b.size(); j++) if (!used[j] && b[j] >= x) { used[j] = true; p = true; break; } if (!p) un++; }
    return un;
}
int main() {
    bool ok = true;
    vector<vector<int>> F = {{4,2,5},{3,6,1}}, B = {{3,5,4},{6,4,7}}; vector<int> out = {1,0};
    for (int i = 0; i < 2; i++) if (Solution().numOfUnplacedFruits(F[i], B[i]) != out[i]) { ok = false; cout << "FAIL 3479 ex" << i + 1 << "\n"; }
    mt19937 rng(3479);
    for (int it = 0; it < 400 && ok; it++) {
        int n = rng() % 10 + 1; vector<int> f(n), b(n); for (auto& x : f) x = rng() % 10 + 1; for (auto& x : b) x = rng() % 10 + 1;
        if (Solution().numOfUnplacedFruits(f, b) != brute(f, b)) { ok = false; cout << "FAIL 3479 brute\n"; }
    }
    if (ok) cout << "OK 3479\n";
}
