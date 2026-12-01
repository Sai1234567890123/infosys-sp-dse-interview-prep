// LC 2876 Count Visited Nodes in a Directed Graph
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> countVisitedNodes(vector<int>& edges) {
        int n = edges.size();
        // functional graph: remove tail nodes with Kahn's algorithm, what remains are cycles
        vector<int> indeg(n, 0), ans(n, 0);
        for (int v : edges) indeg[v]++;
        vector<int> order;
        queue<int> q;
        for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            if (--indeg[edges[u]] == 0) q.push(edges[u]);
        }
        // nodes with indeg > 0 lie on cycles: each gets the cycle length
        for (int i = 0; i < n; i++) {
            if (indeg[i] == 0 || ans[i]) continue;
            vector<int> cyc;
            int u = i;
            do { cyc.push_back(u); u = edges[u]; } while (u != i);   // walk once around the cycle
            for (int u : cyc) ans[u] = cyc.size();
        }
        // tail nodes, in reverse removal order: one more than the node they point to
        for (int i = (int)order.size() - 1; i >= 0; i--) ans[order[i]] = ans[edges[order[i]]] + 1;
        return ans;
    }
};
// ---- tests ----
vector<int> brute(vector<int>& e) {
    int n = e.size(); vector<int> r(n);
    for (int i = 0; i < n; i++) { set<int> s; int u = i; while (!s.count(u)) { s.insert(u); u = e[u]; } r[i] = s.size(); }
    return r;
}
int main() {
    bool ok = true;
    { vector<int> e{1,2,0,0}; if (Solution().countVisitedNodes(e) != vector<int>{3,3,3,4}) { ok = false; cout << "FAIL 2876 ex1\n"; } }
    { vector<int> e{1,2,3,4,0}; if (Solution().countVisitedNodes(e) != vector<int>{5,5,5,5,5}) { ok = false; cout << "FAIL 2876 ex2\n"; } }
    mt19937 rng(21);
    for (int t = 0; t < 300; t++) {
        int n = rng() % 10 + 2; vector<int> e(n); for (int i = 0; i < n; i++) { do e[i] = rng() % n; while (e[i] == i); }
        if (Solution().countVisitedNodes(e) != brute(e)) { ok = false; cout << "FAIL 2876 brute\n"; break; }
    }
    if (ok) cout << "OK 2876\n";
}
