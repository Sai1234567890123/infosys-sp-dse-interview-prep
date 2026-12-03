// LC 815 Bus Routes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numBusesToDestination(vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;
        int R = routes.size();
        unordered_map<int, vector<int>> busesAt;          // stop -> buses that visit it
        for (int b = 0; b < R; b++) for (int s : routes[b]) busesAt[s].push_back(b);
        // BFS where one "level" = one more bus; each bus and each stop is expanded once
        vector<bool> busUsed(R, false);
        unordered_set<int> stopSeen = {source};
        queue<int> q; q.push(source);
        for (int taken = 1; !q.empty(); taken++) {
            for (int sz = q.size(); sz > 0; sz--) {
                int stop = q.front(); q.pop();
                for (int b : busesAt[stop]) {
                    if (busUsed[b]) continue;
                    busUsed[b] = true;                        // board bus b: every stop on it is reachable
                    for (int s : routes[b]) {
                        if (s == target) return taken;
                        if (stopSeen.insert(s).second) q.push(s);
                    }
                }
            }
        }
        return -1;
    }
};
// ---- tests ----
int brute(vector<vector<int>>& routes, int src, int tgt) { // relax: with k buses, which stops are reachable
    if (src == tgt) return 0;
    set<int> reach = {src};
    for (int k = 1; k <= (int)routes.size(); k++) {
        set<int> nxt = reach;
        for (auto& r : routes) { bool on = false; for (int s : r) if (reach.count(s)) on = true; if (on) for (int s : r) nxt.insert(s); }
        reach = nxt;
        if (reach.count(tgt)) return k;
    }
    return -1;
}
int main() {
    bool ok = true;
    {
        vector<vector<int>> r = {{1,2,7},{3,6,7}};
        if (Solution().numBusesToDestination(r, 1, 6) != 2) { ok = false; cout << "FAIL 815 ex1\n"; }
    }
    {
        vector<vector<int>> r = {{7,12},{4,5,15},{6},{15,19},{9,12,13}};
        if (Solution().numBusesToDestination(r, 15, 12) != -1) { ok = false; cout << "FAIL 815 ex2\n"; }
    }
    mt19937 rng(14);
    for (int t = 0; t < 400 && ok; t++) {
        int R = rng() % 6 + 1; vector<vector<int>> r(R);
        for (auto& v : r) { set<int> st; int L = rng() % 4 + 1; while ((int)st.size() < L) st.insert(rng() % 12); v.assign(st.begin(), st.end()); shuffle(v.begin(), v.end(), rng); }
        int s = rng() % 12, g = rng() % 12;
        if (Solution().numBusesToDestination(r, s, g) != brute(r, s, g)) { ok = false; cout << "FAIL 815 brute\n"; }
    }
    if (ok) cout << "OK 815\n";
}
