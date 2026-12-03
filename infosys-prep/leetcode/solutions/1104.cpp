// LC 1104 Path In Zigzag Labelled Binary Tree
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> pathInZigZagTree(int label) {
        vector<int> path;
        int level = 31 - __builtin_clz(label);       // row r holds labels [2^r, 2^(r+1) - 1]
        while (label >= 1) {
            path.push_back(label);
            if (level == 0) break;
            int lo = 1 << level, hi = (1 << (level + 1)) - 1;
            // mirror the label inside its row (undo the zigzag), then the normal parent is /2
            label = (lo + hi - label) / 2;
            level--;
        }
        reverse(path.begin(), path.end());
        return path;
    }
};
// ---- tests ----
int main() {
    bool ok = true;
    ok &= Solution().pathInZigZagTree(14) == vector<int>({1,3,4,14});
    ok &= Solution().pathInZigZagTree(26) == vector<int>({1,2,6,10,26});
    if (!ok) { cout << "FAIL 1104 examples\n"; return 0; }
    // brute: build the zigzag labels row by row for heap positions, then follow parents
    const int ROWS = 14; vector<int> labelOf(1 << ROWS), posOf(1 << ROWS);
    for (int r = 0; r < ROWS; r++) {
        int lo = 1 << r, hi = (1 << (r + 1)) - 1;
        for (int p = lo; p <= hi; p++) { int lab = (r % 2 == 0) ? p : lo + hi - p; labelOf[p] = lab; posOf[lab] = p; }
    }
    for (int lab = 1; lab < (1 << ROWS); lab++) {
        vector<int> exp; for (int p = posOf[lab]; p >= 1; p /= 2) exp.push_back(labelOf[p]);
        reverse(exp.begin(), exp.end());
        if (Solution().pathInZigZagTree(lab) != exp) { cout << "FAIL 1104 brute " << lab << "\n"; return 0; }
    }
    cout << "OK 1104\n";
}
