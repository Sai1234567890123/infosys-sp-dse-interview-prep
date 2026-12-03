// LC 96 Unique Binary Search Trees
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int numTrees(int n) {
        // G[k] = number of BST shapes with k nodes (Catalan numbers)
        vector<long long> G(n + 1, 0);
        G[0] = 1;                                   // empty tree
        for (int k = 1; k <= n; k++)
            for (int root = 1; root <= k; root++)   // root splits keys into root-1 left and k-root right
                G[k] += G[root - 1] * G[k - root];
        return (int)G[n];
    }
};
// ---- tests ----
struct Node { int v; Node *l = nullptr, *r = nullptr; };
string shape(Node* t) { return t ? "(" + shape(t->l) + "," + shape(t->r) + ")" : "."; }
int brute(int n) {   // insert every permutation into a BST and count distinct shapes
    vector<int> p(n); iota(p.begin(), p.end(), 1); set<string> shapes;
    do {
        vector<Node> pool(n); Node* root = nullptr;
        for (int i = 0; i < n; i++) {
            pool[i].v = p[i]; Node** cur = &root;
            while (*cur) cur = p[i] < (*cur)->v ? &(*cur)->l : &(*cur)->r;
            *cur = &pool[i];
        }
        shapes.insert(shape(root));
    } while (next_permutation(p.begin(), p.end()));
    return shapes.size();
}
int main() {
    bool ok = true;
    ok &= Solution().numTrees(3) == 5;
    ok &= Solution().numTrees(1) == 1;
    if (!ok) { cout << "FAIL 96 examples\n"; return 0; }
    for (int n = 1; n <= 8; n++) ok &= Solution().numTrees(n) == brute(n);
    ok &= Solution().numTrees(19) == 1767263190;   // known Catalan number C19
    cout << (ok ? "OK 96" : "FAIL 96 brute") << "\n";
}
