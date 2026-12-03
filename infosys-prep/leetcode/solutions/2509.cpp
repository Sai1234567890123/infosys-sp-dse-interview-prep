// LC 2509 Cycle Length Queries in a Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> cycleLengthQueries(int n, vector<vector<int>>& queries) {
        vector<int> ans;
        for (auto& q : queries) {
            int a = q[0], b = q[1], edges = 0;
            while (a != b) {                 // the larger label is at least as deep: move it to its parent
                if (a > b) a /= 2; else b /= 2;
                edges++;
            }
            ans.push_back(edges + 1);        // tree path a..b plus the new edge
        }
        return ans;
    }
};
// ---- tests ----
int brute(int a, int b) {   // depth(a) + depth(b) - 2 depth(lca) + 1 via ancestor lists
    vector<int> pa, pb; for (int x = a; x; x /= 2) pa.push_back(x); for (int x = b; x; x /= 2) pb.push_back(x);
    for (size_t i = 0; i < pa.size(); i++) for (size_t j = 0; j < pb.size(); j++) if (pa[i] == pb[j]) return i + j + 1;
    return -1;
}
int main() {
    bool ok = true;
    { vector<vector<int>> q{{5,3},{4,7},{2,3}}; ok &= Solution().cycleLengthQueries(3, q) == vector<int>({4,5,3}); }
    { vector<vector<int>> q{{1,2}}; ok &= Solution().cycleLengthQueries(2, q) == vector<int>({2}); }
    if (!ok) { cout << "FAIL 2509 examples\n"; return 0; }
    mt19937 rng(139);
    for (int it = 0; it < 500; it++) {
        int n = 2 + rng() % 29; int mx = (1 << n) - 1; int a = 1 + rng() % mx, b = 1 + rng() % mx; if (a == b) continue;
        vector<vector<int>> q{{a, b}};
        if (Solution().cycleLengthQueries(n, q)[0] != brute(a, b)) { cout << "FAIL 2509 brute\n"; return 0; }
    }
    cout << "OK 2509\n";
}
