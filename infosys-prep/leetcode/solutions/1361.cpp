// LC 1361 Validate Binary Tree Nodes
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool validateBinaryTreeNodes(int n, vector<int>& leftChild, vector<int>& rightChild) {
        vector<int> indeg(n, 0);
        for (int i = 0; i < n; i++) {
            if (leftChild[i] != -1 && ++indeg[leftChild[i]] > 1) return false;    // two parents
            if (rightChild[i] != -1 && ++indeg[rightChild[i]] > 1) return false;
        }
        int root = -1;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) { if (root != -1) return false; root = i; }   // exactly one root
        if (root == -1) return false;                                        // everything is in a cycle
        // with one parent each, the tree is valid iff the root reaches all n nodes (no separate cycles)
        int seen = 0;
        vector<int> st{root};
        while (!st.empty()) {
            int u = st.back(); st.pop_back(); seen++;
            if (leftChild[u] != -1) st.push_back(leftChild[u]);
            if (rightChild[u] != -1) st.push_back(rightChild[u]);
        }
        return seen == n;
    }
};
// ---- tests ----
bool brute(int n, vector<int>& L, vector<int>& R) {   // some root whose walk visits every node exactly once
    for (int r = 0; r < n; r++) {
        vector<int> vis(n, 0); vector<int> st{r}; bool good = true; int cnt = 0;
        while (!st.empty() && good) { int u = st.back(); st.pop_back(); if (vis[u]) { good = false; break; } vis[u] = 1; cnt++;
            if (L[u] != -1) st.push_back(L[u]);
            if (R[u] != -1) st.push_back(R[u]); }
        if (good && cnt == n) return true;
    }
    return false;
}
int main() {
    bool ok = true;
    { vector<int> l{1,-1,3,-1}, r{2,-1,-1,-1}; ok &= Solution().validateBinaryTreeNodes(4, l, r) == true; }
    { vector<int> l{1,-1,3,-1}, r{2,3,-1,-1}; ok &= Solution().validateBinaryTreeNodes(4, l, r) == false; }
    { vector<int> l{1,0}, r{-1,-1}; ok &= Solution().validateBinaryTreeNodes(2, l, r) == false; }
    mt19937 rng(109);
    for (int it = 0; it < 1000 && ok; it++) {
        int n = 1 + rng() % 6; vector<int> l(n, -1), r(n, -1);
        if (rng() % 2) {   // start from a valid tree and maybe corrupt it
            for (int v = 1; v < n; v++) while (true) { int u = rng() % v; int& s = (rng() % 2) ? l[u] : r[u]; if (s == -1) { s = v; break; } }
            vector<int> p(n); iota(p.begin(), p.end(), 0); shuffle(p.begin(), p.end(), rng);
            vector<int> l2(n), r2(n); for (int i = 0; i < n; i++) { l2[p[i]] = l[i] == -1 ? -1 : p[l[i]]; r2[p[i]] = r[i] == -1 ? -1 : p[r[i]]; }
            l = l2; r = r2;
            if (rng() % 2) { int i = rng() % n; (rng() % 2 ? l[i] : r[i]) = (int)(rng() % (n + 1)) - 1; }
        } else for (int i = 0; i < n; i++) { l[i] = (int)(rng() % (n + 1)) - 1; r[i] = (int)(rng() % (n + 1)) - 1; }
        if (Solution().validateBinaryTreeNodes(n, l, r) != brute(n, l, r)) ok = false;
    }
    cout << (ok ? "OK 1361" : "FAIL 1361") << "\n";
}
