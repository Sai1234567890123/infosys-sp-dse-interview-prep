// LC 133 Clone Graph
#include <bits/stdc++.h>
using namespace std;
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
class Solution {
    unordered_map<Node*, Node*> copyOf;      // original node -> its clone (also the visited set)
public:
    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        auto it = copyOf.find(node);
        if (it != copyOf.end()) return it->second;   // already cloned: reuse, this stops cycles
        Node* c = new Node(node->val);
        copyOf[node] = c;                    // register BEFORE recursing into neighbours
        for (Node* nb : node->neighbors) c->neighbors.push_back(cloneGraph(nb));
        return c;
    }
};
// ---- tests ----
Node* buildGraph(const vector<vector<int>>& adj, vector<Node*>& nodes) {
    nodes.clear(); for (size_t i = 0; i < adj.size(); i++) nodes.push_back(new Node(i + 1));
    for (size_t i = 0; i < adj.size(); i++) for (int v : adj[i]) nodes[i]->neighbors.push_back(nodes[v - 1]);
    return adj.empty() ? nullptr : nodes[0];
}
// read back adjacency from a clone, checking that no original node is reused
bool checkClone(Node* c, const vector<vector<int>>& adj, const vector<Node*>& orig) {
    if (adj.empty()) return c == nullptr;
    if (!c) return false;
    set<Node*> origSet(orig.begin(), orig.end());
    map<int, Node*> byVal; queue<Node*> q; q.push(c); byVal[c->val] = c;
    while (!q.empty()) { Node* x = q.front(); q.pop(); if (origSet.count(x)) return false;
        for (Node* y : x->neighbors) { if (byVal.count(y->val)) { if (byVal[y->val] != y) return false; } else { byVal[y->val] = y; q.push(y); } } }
    if (byVal.size() != adj.size()) return false;
    for (size_t i = 0; i < adj.size(); i++) {
        Node* x = byVal[i + 1]; vector<int> got; for (Node* y : x->neighbors) got.push_back(y->val);
        if (got != adj[i]) return false;
    }
    return true;
}
int main() {
    bool ok = true;
    vector<Node*> nodes;
    for (auto adj : vector<vector<vector<int>>>{{{2,4},{1,3},{2,4},{1,3}}, {{}}, {}}) {
        Node* g = buildGraph(adj, nodes);
        if (!checkClone(Solution().cloneGraph(g), adj, nodes)) { ok = false; cout << "example failed\n"; }
    }
    mt19937 rng(73);
    for (int it = 0; it < 300 && ok; it++) {       // random connected graphs
        int n = 1 + rng() % 8; vector<vector<int>> adj(n); set<pair<int,int>> e;
        for (int i = 1; i < n; i++) { int p = rng() % i; e.insert({p, i}); }
        for (int t = 0; t < n; t++) { int a = rng() % n, b = rng() % n; if (a != b) e.insert({min(a,b), max(a,b)}); }
        for (auto [a, b] : e) { adj[a].push_back(b + 1); adj[b].push_back(a + 1); }
        Node* g = buildGraph(adj, nodes);
        if (!checkClone(Solution().cloneGraph(g), adj, nodes)) { ok = false; cout << "random failed\n"; }
    }
    cout << (ok ? "OK 133" : "FAIL 133") << "\n";
}
