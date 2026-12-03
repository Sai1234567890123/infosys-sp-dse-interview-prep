// LC 2242 Maximum Score of a Node Sequence
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maximumScore(vector<int>& scores, vector<vector<int>>& edges) {
        int n = scores.size();
        // for each node keep only its 3 best-scoring neighbours: when we fix the middle edge (a,b),
        // at most 2 of a's candidates can clash (with b and with b's pick), so a 3rd is enough
        vector<vector<int>> top(n);
        auto add = [&](int u, int v) {
            top[u].push_back(v);
            sort(top[u].begin(), top[u].end(), [&](int x, int y) { return scores[x] > scores[y]; });
            if (top[u].size() > 3) top[u].pop_back();
        };
        for (auto& e : edges) { add(e[0], e[1]); add(e[1], e[0]); }

        int best = -1;
        for (auto& e : edges) {                    // sequence x - a - b - y with (a,b) as middle edge
            int a = e[0], b = e[1];
            for (int x : top[a]) {
                if (x == b) continue;
                for (int y : top[b]) {
                    if (y == a || y == x) continue;
                    best = max(best, scores[x] + scores[a] + scores[b] + scores[y]);  // <= 4e8 fits int
                }
            }
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& sc, vector<vector<int>>& edges) {
    int n = sc.size(); vector<vector<int>> adj(n, vector<int>(n, 0));
    for (auto& e : edges) adj[e[0]][e[1]] = adj[e[1]][e[0]] = 1;
    int best = -1;
    for (int a = 0; a < n; a++) for (int b = 0; b < n; b++) for (int c = 0; c < n; c++) for (int d = 0; d < n; d++) {
        if (a == b || a == c || a == d || b == c || b == d || c == d) continue;
        if (adj[a][b] && adj[b][c] && adj[c][d]) best = max(best, sc[a] + sc[b] + sc[c] + sc[d]);
    }
    return best;
}
int main() {
    bool ok = true;
    { vector<int> s{5,2,9,8,4}; vector<vector<int>> e{{0,1},{1,2},{2,3},{0,2},{1,3},{2,4}}; ok &= Solution().maximumScore(s, e) == 24; }
    { vector<int> s{9,20,6,4,11,12}; vector<vector<int>> e{{0,3},{5,3},{2,4},{1,3}}; ok &= Solution().maximumScore(s, e) == -1; }
    mt19937 rng(19);
    for (int it = 0; it < 400 && ok; it++) {
        int n = 4 + rng() % 5; vector<int> s(n); for (auto& x : s) x = 1 + rng() % 20;
        vector<vector<int>> e; int p = rng() % 100;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if ((int)(rng() % 100) < p) e.push_back({i, j});
        if (Solution().maximumScore(s, e) != brute(s, e)) { ok = false; cout << "mismatch\n"; }
    }
    cout << (ok ? "OK 2242" : "FAIL 2242") << "\n";
}
