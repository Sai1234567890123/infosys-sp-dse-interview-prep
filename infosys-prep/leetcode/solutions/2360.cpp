// LC 2360 Longest Cycle in a Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestCycle(vector<int>& edges) {
        int n = edges.size(), best = -1, clock = 1;
        vector<int> when(n, 0);                   // global time a node was first visited (0 = never)
        for (int s = 0; s < n; s++) {
            if (when[s]) continue;
            int startTime = clock, v = s;
            while (v != -1 && !when[v]) {         // follow the single out-edge
                when[v] = clock++;
                v = edges[v];
            }
            // hit a node visited in THIS walk -> found a new cycle
            if (v != -1 && when[v] >= startTime) best = max(best, clock - when[v]);
        }
        return best;
    }
};
// ---- tests ----
int brute(vector<int>& e) {   // from each node walk up to n steps and see if we come back
    int n = e.size(), best = -1;
    for (int s = 0; s < n; s++) { int v = e[s];
        for (int step = 1; step <= n && v != -1; step++) { if (v == s) { best = max(best, step); break; } v = e[v]; } }
    return best;
}
int main() {
    bool ok = true;
    { Solution s; vector<int> e = {3,3,4,2,3}; if (s.longestCycle(e) != 3) { ok = false; cout << "FAIL 2360 ex1\n"; } }
    { Solution s; vector<int> e = {2,-1,3,1}; if (s.longestCycle(e) != -1) { ok = false; cout << "FAIL 2360 ex2\n"; } }
    mt19937 rng(2360);
    for (int it = 0; it < 500 && ok; it++) {
        int n = rng() % 10 + 2; vector<int> e(n);
        for (int i = 0; i < n; i++) { int t; do t = (int)(rng() % (n + 1)) - 1; while (t == i); e[i] = t; }
        Solution s; if (s.longestCycle(e) != brute(e)) { ok = false; cout << "FAIL 2360 brute\n"; }
    }
    if (ok) cout << "OK 2360\n";
}
