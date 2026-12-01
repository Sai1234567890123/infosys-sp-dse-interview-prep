// LC 1376 Time Needed to Inform All Employees
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numOfMinutes(int n, int headID, vector<int>& manager, vector<int>& informTime) {
        vector<vector<int>> subs(n);
        for (int i = 0; i < n; i++) if (manager[i] != -1) subs[manager[i]].push_back(i);
        // BFS from the head: time[v] = time[manager] + informTime[manager]
        vector<int> t(n, 0);
        queue<int> q; q.push(headID);
        int best = 0;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            best = max(best, t[u]);                // answer = longest root-to-node path
            for (int v : subs[u]) { t[v] = t[u] + informTime[u]; q.push(v); }
        }
        return best;
    }
};
// ---- tests ----
int main() {
    Solution sol; bool ok = true;
    vector<int> m1 = {-1}, i1 = {0}, m2 = {2,2,-1,2,2,2}, i2 = {0,0,1,0,0,0};
    ok &= sol.numOfMinutes(1, 0, m1, i1) == 0;
    ok &= sol.numOfMinutes(6, 2, m2, i2) == 1;
    mt19937 rng(127);
    for (int t = 0; t < 300 && ok; t++) {     // brute: walk up from every employee
        int n = rng() % 10 + 1; vector<int> perm(n); iota(perm.begin(), perm.end(), 0); shuffle(perm.begin(), perm.end(), rng);
        vector<int> mg(n, -1), it(n, 0);
        for (int i = 1; i < n; i++) mg[perm[i]] = perm[rng() % i];
        for (int i = 0; i < n; i++) if (mg[i] != -1) it[mg[i]] = rng() % 5 + 1;
        int br = 0; for (int i = 0; i < n; i++) { int s = 0, u = i; while (mg[u] != -1) { s += it[mg[u]]; u = mg[u]; } br = max(br, s); }
        if (sol.numOfMinutes(n, perm[0], mg, it) != br) ok = false;
    }
    puts(ok ? "OK 1376" : "FAIL 1376");
}
