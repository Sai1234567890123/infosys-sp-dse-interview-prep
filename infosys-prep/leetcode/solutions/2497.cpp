// LC 2497 Maximum Star Sum of a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxStarSum(vector<int>& vals, vector<vector<int>>& edges, int k) {
        int n = vals.size();
        vector<vector<int>> nb(n);                 // positive neighbour values only
        for (auto& e : edges) {
            if (vals[e[1]] > 0) nb[e[0]].push_back(vals[e[1]]);
            if (vals[e[0]] > 0) nb[e[1]].push_back(vals[e[0]]);
        }
        int best = INT_MIN;
        for (int v = 0; v < n; v++) {
            sort(nb[v].rbegin(), nb[v].rend());    // take the k largest positive neighbours
            int s = vals[v];
            for (int i = 0; i < (int)nb[v].size() && i < k; i++) s += nb[v][i];
            best = max(best, s);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& vals, vector<vector<int>>& edges, int k) {
    int n = vals.size(), best = INT_MIN;
    for (int c = 0; c < n; c++) {
        vector<int> nb; for (auto& e : edges) { if (e[0] == c) nb.push_back(e[1]); if (e[1] == c) nb.push_back(e[0]); }
        int d = nb.size();
        for (int m = 0; m < (1 << d); m++) if (__builtin_popcount(m) <= k) {
            int s = vals[c]; for (int i = 0; i < d; i++) if (m >> i & 1) s += vals[nb[i]]; best = max(best, s); }
    }
    return best;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> v = {1,2,3,4,10,-10,-20}; vector<vector<int>> e = {{0,1},{1,2},{1,3},{3,4},{3,5},{3,6}};
      if (s.maxStarSum(v, e, 2) != 16) { ok = false; cout << "FAIL 2497 ex1\n"; } }
    { Solution s; vector<int> v = {-5}; vector<vector<int>> e; if (s.maxStarSum(v, e, 0) != -5) { ok = false; cout << "FAIL 2497 ex2\n"; } }
    mt19937 rng(2497);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 8 + 1; vector<int> v(n); for (int& x : v) x = (int)(rng() % 21) - 10;
        vector<vector<int>> e; for (int a = 0; a < n; a++) for (int b = a + 1; b < n; b++) if (rng() % 3 == 0) e.push_back({a, b});
        int k = rng() % n;
        Solution s; if (s.maxStarSum(v, e, k) != brute(v, e, k)) { ok = false; cout << "FAIL 2497 brute\n"; }
    }
    if (ok) cout << "OK 2497\n";
}
