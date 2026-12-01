// LC 1643 Kth Smallest Instructions
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    string kthSmallestPath(vector<int>& destination, int k) {
        int v = destination[0], h = destination[1];
        long long C[31][31] = {};                        // Pascal's triangle up to 30
        for (int i = 0; i <= 30; i++) { C[i][0] = 1; for (int j = 1; j <= i; j++) C[i][j] = C[i-1][j-1] + C[i-1][j]; }
        string res;
        while (h > 0 || v > 0) {
            if (h == 0) { res += 'V'; v--; continue; }
            // number of paths that start with 'H' (the lexicographically smaller choice)
            long long startH = C[h - 1 + v][v];
            if (k <= startH) { res += 'H'; h--; }
            else { res += 'V'; v--; k -= startH; }        // skip all the 'H...' paths
        }
        return res;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    { vector<int> d{2,3}; ok &= Solution().kthSmallestPath(d, 1) == "HHHVV"; }
    { vector<int> d{2,3}; ok &= Solution().kthSmallestPath(d, 2) == "HHVHV"; }
    { vector<int> d{2,3}; ok &= Solution().kthSmallestPath(d, 3) == "HHVVH"; }
    for (int r = 1; r <= 5 && ok; r++) for (int c = 1; c <= 5 && ok; c++) {
        string s = string(c, 'H') + string(r, 'V'); int k = 1;
        do { vector<int> d{r, c}; if (Solution().kthSmallestPath(d, k) != s) { ok = false; cout << "FAIL 1643 brute\n"; } k++; }
        while (next_permutation(s.begin(), s.end()));
    }
    cout << (ok ? "OK 1643" : "FAIL 1643") << "\n";
}
