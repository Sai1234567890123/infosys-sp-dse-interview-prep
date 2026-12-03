// LC 1253 Reconstruct a 2-Row Binary Matrix
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> reconstructMatrix(int upper, int lower, vector<int>& colsum) {
        int n = colsum.size();
        vector<vector<int>> m(2, vector<int>(n, 0));
        // columns with sum 2 are forced: one in each row
        for (int i = 0; i < n; i++) if (colsum[i] == 2) { m[0][i] = m[1][i] = 1; upper--; lower--; }
        for (int i = 0; i < n; i++) if (colsum[i] == 1) {
            if (upper > 0) { m[0][i] = 1; upper--; }   // fill the top row first
            else           { m[1][i] = 1; lower--; }
        }
        if (upper != 0 || lower != 0) return {};      // some row sum missed (or went negative)
        return m;
    }
};
// ---- tests ----
bool valid(int u, int l, vector<int> c, vector<vector<int>> m) {
    if (m.size() != 2) return false;
    int su = 0, sl = 0;
    for (size_t i = 0; i < c.size(); i++) { if (m[0][i] + m[1][i] != c[i]) return false; su += m[0][i]; sl += m[1][i]; }
    return su == u && sl == l;
}
bool feasible(int u, int l, vector<int> c) {   // brute: try every split of the 1-columns
    vector<int> ones; int t = 0; for (size_t i = 0; i < c.size(); i++) { if (c[i] == 1) ones.push_back(i); if (c[i] == 2) t++; }
    for (int mask = 0; mask < (1 << ones.size()); mask++) { int a = __builtin_popcount(mask); if (t + a == u && t + (int)ones.size() - a == l) return true; }
    return false;
}
int main() {
    bool ok = true;
    auto chk = [&](int u, int l, vector<int> c, bool exist) {
        auto r = Solution().reconstructMatrix(u, l, c);
        if (exist ? !valid(u, l, c, r) : !r.empty()) { ok = false; puts("FAIL 1253"); } };
    chk(2, 1, {1,1,1}, true); chk(2, 3, {2,2,1,1}, false); chk(5, 5, {2,1,2,0,1,0,1,2,0,1}, true);
    mt19937 rng(4);
    for (int t = 0; t < 400; t++) {
        int n = rng() % 8 + 1; vector<int> c(n); for (auto& x : c) x = rng() % 3;
        int u = rng() % (n + 1), l = rng() % (n + 1);
        chk(u, l, c, feasible(u, l, c));
    }
    if (ok) puts("OK 1253");
}
