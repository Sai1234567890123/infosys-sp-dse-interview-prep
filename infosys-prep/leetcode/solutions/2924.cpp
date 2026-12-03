// LC 2924 Find Champion II
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findChampion(int n, vector<vector<int>>& edges) {
        vector<int> indeg(n, 0);
        for (auto& e : edges) indeg[e[1]]++;      // e[1] is weaker than someone
        int champ = -1;
        for (int i = 0; i < n; i++) {
            if (indeg[i] == 0) {
                if (champ != -1) return -1;       // two undefeated teams: no unique champion
                champ = i;
            }
        }
        return champ;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<vector<int>> a = {{0,1},{1,2}}, b = {{0,2},{1,3},{1,2}};
    ok &= sol.findChampion(3, a) == 0;
    ok &= sol.findChampion(4, b) == -1;
    mt19937 rng(139);
    for (int t = 0; t < 300 && ok; t++) {      // brute: champion must reach everyone (DAG from a random order)
        int n = rng() % 6 + 1; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<vector<bool>> r(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) if (rng() % 3 == 0) r[perm[i]][perm[j]] = true;
        for (int k = 0; k < n; k++) for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][k] && r[k][j]) r[i][j] = true;
        vector<vector<int>> e; for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) if (r[i][j]) e.push_back({i, j});
        int br = -1;
        for (int i = 0; i < n; i++) { bool all = true; for (int j = 0; j < n; j++) if (j != i && !r[i][j]) all = false; if (all) br = i; }
        if (sol.findChampion(n, e) != br) ok = false;
    }
    puts(ok ? "OK 2924" : "FAIL 2924");
}
