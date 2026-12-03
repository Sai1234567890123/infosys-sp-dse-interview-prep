// LC 2998 Minimum Number of Operations to Make X and Y Equal
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int minimumOperationsToMakeEqual(int x, int y) {
        if (x <= y) return y - x;                      // only +1 steps can increase x
        // BFS over values; never useful to go above x + (x - y) since going down by 1s costs x - y
        int LIM = 2 * x - y + 1;
        vector<int> dist(LIM + 1, -1);
        queue<int> q; q.push(x); dist[x] = 0;
        while (!q.empty()) {
            int v = q.front(); q.pop();
            if (v == y) return dist[v];
            int nxt[4] = {v - 1, v + 1, v % 11 == 0 ? v / 11 : -1, v % 5 == 0 ? v / 5 : -1};
            for (int w : nxt)
                if (w >= 1 && w <= LIM && dist[w] < 0) { dist[w] = dist[v] + 1; q.push(w); }
        }
        return x - y;                                  // not reached (y is always reachable by -1 steps)
    }
};
// ---- tests ----
int brute(int x, int y) {                              // same moves, much larger search space
    const int LIM = 60000; vector<int> d(LIM + 1, -1); queue<int> q; q.push(x); d[x] = 0;
    while (!q.empty()) { int v = q.front(); q.pop(); if (v == y) return d[v];
        vector<int> nx{v - 1, v + 1}; if (v % 11 == 0) nx.push_back(v / 11); if (v % 5 == 0) nx.push_back(v / 5);
        for (int w : nx) if (w >= 1 && w <= LIM && d[w] < 0) { d[w] = d[v] + 1; q.push(w); } }
    return -1;
}
int main() {
    bool ok = true;
    ok &= Solution().minimumOperationsToMakeEqual(26, 1) == 3;
    ok &= Solution().minimumOperationsToMakeEqual(54, 2) == 4;
    ok &= Solution().minimumOperationsToMakeEqual(25, 30) == 5;
    mt19937 rng(127);
    for (int it = 0; it < 300 && ok; it++) {
        int x = 1 + rng() % 10000, y = 1 + rng() % (rng() % 2 ? 10000 : 50);
        if (Solution().minimumOperationsToMakeEqual(x, y) != brute(x, y)) { ok = false; cout << "mismatch " << x << " " << y << "\n"; }
    }
    cout << (ok ? "OK 2998" : "FAIL 2998") << "\n";
}
