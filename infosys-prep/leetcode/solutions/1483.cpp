// LC 1483 Kth Ancestor of a Tree Node
#include <bits/stdc++.h>
using namespace std;
class TreeAncestor {
    static const int LOG = 16;                  // 2^16 > 5*10^4
    vector<array<int, LOG>> up;                 // up[v][j] = 2^j-th ancestor of v, or -1
public:
    TreeAncestor(int n, vector<int>& parent) {
        up.assign(n, {});
        for (int v = 0; v < n; v++) up[v][0] = parent[v];
        for (int j = 1; j < LOG; j++)
            for (int v = 0; v < n; v++) {
                int mid = up[v][j - 1];           // jump 2^(j-1), then another 2^(j-1)
                up[v][j] = (mid == -1) ? -1 : up[mid][j - 1];
            }
    }

    int getKthAncestor(int node, int k) {
        // write k in binary and take one jump per set bit
        for (int j = 0; j < LOG && node != -1; j++)
            if (k >> j & 1) node = up[node][j];
        return node;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    {
        vector<int> p = {-1, 0, 0, 1, 1, 2, 2};
        TreeAncestor t(7, p);
        if (t.getKthAncestor(3, 1) != 1 || t.getKthAncestor(5, 2) != 0 || t.getKthAncestor(6, 3) != -1) { ok = false; cout << "FAIL 1483 ex1\n"; }
    }
    mt19937 rng(10);
    for (int t = 0; t < 300 && ok; t++) {
        int n = rng() % 40 + 1; vector<int> p(n); p[0] = -1;
        for (int i = 1; i < n; i++) p[i] = rng() % i;
        TreeAncestor ta(n, p);
        for (int qq = 0; qq < 30; qq++) {
            int v = rng() % n, k = rng() % n + 1, b = v;
            for (int s = 0; s < k && b != -1; s++) b = p[b];   // walk up one step at a time
            if (ta.getKthAncestor(v, k) != b) { ok = false; cout << "FAIL 1483 brute\n"; break; }
        }
    }
    if (ok) cout << "OK 1483\n";
}
