// LC 789 Escape The Ghosts
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool escapeGhosts(vector<vector<int>>& ghosts, vector<int>& target) {
        int mine = abs(target[0]) + abs(target[1]);            // my Manhattan distance from (0,0)
        for (auto& g : ghosts) {
            int theirs = abs(g[0] - target[0]) + abs(g[1] - target[1]);
            if (theirs <= mine) return false;   // this ghost can wait at the target (ties lose)
        }
        return true;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { Solution s; vector<vector<int>> g = {{1,0},{0,3}}; vector<int> t = {0,1}; if (s.escapeGhosts(g, t) != true) { ok = false; cout << "FAIL 789 ex1\n"; } }
    { Solution s; vector<vector<int>> g = {{1,0}}; vector<int> t = {2,0}; if (s.escapeGhosts(g, t) != false) { ok = false; cout << "FAIL 789 ex2\n"; } }
    { Solution s; vector<vector<int>> g = {{2,0}}; vector<int> t = {1,0}; if (s.escapeGhosts(g, t) != false) { ok = false; cout << "FAIL 789 ex3\n"; } }
    if (ok) cout << "OK 789\n";
}
