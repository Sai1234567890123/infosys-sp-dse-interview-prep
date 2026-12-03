// LC 2097 Valid Arrangement of Pairs
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // numbers = nodes, pairs = directed edges; a valid arrangement is an Euler path
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> bal;                 // out-degree minus in-degree
        adj.reserve(pairs.size() * 2); bal.reserve(pairs.size() * 2);
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            bal[p[0]]++; bal[p[1]]--;
        }
        int start = pairs[0][0];                     // any node works if it is an Euler circuit
        for (auto& [v, d] : bal) if (d == 1) { start = v; break; }   // path must start where out = in + 1
        // Hierholzer: walk unused edges; when stuck, the node goes to the path (in reverse order)
        vector<int> st{start}, path;
        while (!st.empty()) {
            int u = st.back();
            auto& out = adj[u];
            if (!out.empty()) {
                st.push_back(out.back());
                out.pop_back();                      // use edge u -> v once
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }
        reverse(path.begin(), path.end());
        vector<vector<int>> res;
        for (size_t i = 0; i + 1 < path.size(); i++) res.push_back({path[i], path[i + 1]});
        return res;
    }
};
// ---- tests ----
bool valid(vector<vector<int>> pairs, vector<vector<int>> r) {
    if (r.size() != pairs.size()) return false;
    for (size_t i = 1; i < r.size(); i++) if (r[i - 1][1] != r[i][0]) return false;
    sort(pairs.begin(), pairs.end()); sort(r.begin(), r.end());
    return pairs == r;
}
int main() {
    bool ok = true;
    vector<vector<vector<int>>> ex = {{{5,1},{4,5},{11,9},{9,4}}, {{1,3},{3,2},{2,1}}, {{1,2},{1,3},{2,1}}};
    for (auto& p : ex) { auto q = p; if (!valid(p, Solution().validArrangement(q))) { ok = false; cout << "example failed\n"; } }
    mt19937 rng(2097);
    for (int it = 0; it < 500 && ok; it++) {
        // random walk with distinct edges and no self loops -> a valid input with an Euler path
        int V = 2 + rng() % 5, len = 1 + rng() % 12, cur = rng() % V;
        set<pair<int,int>> used; vector<vector<int>> p;
        for (int s = 0; s < len; s++) {
            vector<int> cand; for (int v = 0; v < V; v++) if (v != cur && !used.count({cur, v})) cand.push_back(v);
            if (cand.empty()) break;
            int v = cand[rng() % cand.size()]; used.insert({cur, v}); p.push_back({cur * 7 + 3, v * 7 + 3}); cur = v;
        }
        shuffle(p.begin(), p.end(), rng);
        auto q = p;
        if (!valid(p, Solution().validArrangement(q))) { ok = false; cout << "random failed\n"; }
    }
    cout << (ok ? "OK 2097" : "FAIL 2097") << "\n";
}
