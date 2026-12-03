// LC 851 Loud and Rich
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> loudAndRich(vector<vector<int>>& richer, vector<int>& quiet) {
        int n = quiet.size();
        vector<vector<int>> richerThan(n);            // richerThan[x] = people directly richer than x
        for (auto &r : richer) richerThan[r[1]].push_back(r[0]);
        vector<int> ans(n, -1);
        function<int(int)> dfs = [&](int x) {
            if (ans[x] != -1) return ans[x];          // memo: each person solved once
            ans[x] = x;
            for (int y : richerThan[x]) {
                int c = dfs(y);                       // quietest among everyone at least as rich as y
                if (quiet[c] < quiet[ans[x]]) ans[x] = c;
            }
            return ans[x];
        };
        for (int x = 0; x < n; x++) dfs(x);
        return ans;
    }
};
// ---- tests ----
vector<int> brute(const vector<vector<int>>& richer, const vector<int>& q) {
    int n = q.size(); vector<vector<int>> r(n, vector<int>(n, 0));   // r[a][b]: a definitely >= b in money
    for (int i = 0; i < n; i++) r[i][i] = 1;
    for (auto &e : richer) r[e[0]][e[1]] = 1;
    for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = 1;
    vector<int> ans(n);
    for (int x = 0; x < n; x++) { int b = x; for (int y = 0; y < n; y++) if (r[y][x] && q[y] < q[b]) b = y; ans[x] = b; }
    return ans;
}
int main() {
    bool ok = true;
    { vector<vector<int>> r{{1,0},{2,1},{3,1},{3,7},{4,3},{5,3},{6,3}}; vector<int> q{3,2,5,4,6,1,7,0};
      ok &= Solution().loudAndRich(r, q) == vector<int>({5,5,2,5,4,5,6,7}); }
    { vector<vector<int>> r; vector<int> q{0}; ok &= Solution().loudAndRich(r, q) == vector<int>({0}); }
    if (!ok) cout << "FAIL 851 example\n";
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 1 + rng() % 8; vector<int> perm(n), q(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        iota(q.begin(), q.end(), 0); shuffle(q.begin(), q.end(), rng);
        vector<vector<int>> r;                         // perm order = wealth order, so no cycles
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) r.push_back({perm[i], perm[j]});
        if (Solution().loudAndRich(r, q) != brute(r, q)) { ok = false; cout << "FAIL 851 brute\n"; }
    }
    if (ok) cout << "OK 851\n";
}
